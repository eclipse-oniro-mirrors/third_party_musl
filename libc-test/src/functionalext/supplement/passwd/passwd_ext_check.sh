#!/bin/sh
# Copyright (c) 2026 Huawei Device Co., Ltd.
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

set -eu
export LC_ALL=C
umask 077

usage()
{
    echo "collect {baseline|enabled|disabled} BIN_DIR NEW_RESULT_DIR [BASELINE_PROBE]" >&2
    echo "compare BASE_DIR ON_DIR OFF_DIR BASE_LIBC ON_LIBC OFF_LIBC" >&2
    exit 2
}

# Drop setup/loader I/O, PIDs and varying fd numbers. Keep the syscall,
# pathname and bytes read. Reject extra opens and incomplete trace windows.
trace_case()
{
    case_name=$1
    log=$out/$case_name.trace
    strace -f -qq -e trace=open,openat,read,write -o "$log" \
        "$probe" --trace "$case_name"
    awk -v test="$case_name" '
    BEGIN {
        primary = (test ~ /^(getpw|pw|badpw)/ || test == "miss") ? "/etc/passwd" : "/etc/group"
        missing = (test == "empty" || test ~ /^badpw/)
    }
    /write\(1, "PW_BEGIN/ { active = 1; starts++; next }
    /write\(1, "PW_END/ { active = 0; ends++; next }
    !active { next }
    /open(at)?\(/ {
        split($0, parts, "\"")
        path = parts[2]
        if (++opens == 1) {
            if (path != primary) exit 1
        } else if (opens != 2 || path != primary "_ext" || (!missing && !eof)) {
            exit 1
        }
        op = ($0 ~ /openat\(/) ? "openat" : "open"
        if (missing && opens == 1) {
            if ($0 !~ / = -1 ENOENT /) exit 1
            print op, path, "ENOENT"
            fd = -1
        } else {
            if ($NF !~ /^[0-9]+$/) exit 1
            fd = $NF
            print op, path
        }
        eof = 0
        next
    }
    /read\(/ {
        sub(/^.*read\(/, "")
        split($0, fields, ",")
        if (!opens || fields[1] != fd || $NF !~ /^[0-9]+$/ || eof) exit 1
        if ($NF == 0) eof = 1
        else data[opens] = 1
        print "read", path, $NF
    }
    END {
        if (active || starts != 1 || ends != 1) exit 1
        if (test ~ /disabled$/) exit !(opens == 1 && data[1] && eof)
        if (test ~ /^badpw/) exit !(opens == 2 && data[2] && eof)
        if (test == "empty" || test == "pwempty") exit !(opens == 2 && eof && !data[2])
        if (test == "invalid") exit !(opens == 2 && data[1] && data[2] && eof)
        if (test == "miss") exit !(opens == 2 && data[1] && data[2])
        exit !(opens == 1 && data[1])
    }' "$log" > "$out/$case_name.seq" || {
        echo "unexpected file accesses in $log" >&2
        exit 1
    }
}

normal="getpwuid getpwnam getgrgid getgrnam getgrouplist"
collect()
{
    mode=$1
    bin=$(cd "$2" && pwd)
    mkdir "$3"
    out=$(cd "$3" && pwd)
    probe=$bin/passwd_ext_scenarios
    "$probe" --abi > "$out/abi.log"
    if [ "$mode" != baseline ]; then
        "$probe" --strict > "$out/scenarios.log" || {
            cat "$out/scenarios.log" >&2
            exit 1
        }
        if [ "$mode" = enabled ]; then
            grep -qx 'musl_extended_function=true' "$out/scenarios.log"
            suite=passwd_ext_fallback
            "$4" --compat > "$out/compat.log"
            cksum < "$4" > "$out/legacy"
        else
            grep -qx 'musl_extended_function=false' "$out/scenarios.log"
            suite=passwd_ext_unchanged
        fi
        "$bin/$suite" > "$out/suite.log" || {
            cat "$out/suite.log" >&2
            exit 1
        }
        if grep -i skip "$out/suite.log"; then exit 1; fi
    else
        cksum < "$probe" > "$out/legacy"
    fi
    for name in $normal; do trace_case "$name"; done
    if [ "$mode" = enabled ]; then
        for name in miss empty invalid badpwuid badpwnam pwempty; do trace_case "$name"; done
    elif [ "$mode" = disabled ]; then
        for name in pwdisabled grdisabled; do trace_case "$name"; done
    fi
    # Use a dedicated writable directory for fgetpwent_r scratch files.
    mkdir "$out/work"
    for name in getgrnam getgrgid getpwent getspnam setgrent setpwent getpw_r getgrent \
        getgrouplist getgrgid_r getgrnam_r getpwent_r fgetpwent_r getgrent_r \
        getpwnam_r-crash getpwnam_r-errno; do
        (cd "$out/work" && "$bin/$name") > "$out/$name.log" 2>&1 || {
            cat "$out/$name.log" >&2
            echo "failed: $name" >&2
            exit 1
        }
        echo "$name PASS" >> "$out/regression"
    done
    echo "$mode" > "$out/complete"
}

symbols()
{
    "${READELF:-readelf}" -W --dyn-syms "$1" > "$2/dynsym"
    awk '
    BEGIN {
        split("getpwuid getpwnam setpwent getpwent endpwent getpwent_r " \
              "getgrgid getgrnam setgrent getgrent endgrent getgrent_r getgrouplist", names)
        for (i in names) required[names[i]] = 1
    }
    $4 == "FUNC" && ($5 == "GLOBAL" || $5 == "WEAK") && $6 == "DEFAULT" && $7 != "UND" {
        name = $8
        sub(/@.*/, "", name)
        if (name in required) { found[name] = 1; print $5, $8 }
    }
    END { for (name in required) if (!(name in found)) { print "missing", name > "/dev/stderr"; exit 1 } }
    ' "$2/dynsym" > "$2/exports"
    sort -o "$2/exports" "$2/exports"
}

case ${1-} in
    collect)
        case ${2-} in
            baseline|disabled) [ "$#" = 4 ] || usage ;;
            enabled) [ "$#" = 5 ] || usage ;;
            *) usage ;;
        esac
        shift
        collect "$@"
        ;;
    compare)
        [ "$#" = 7 ] || usage
        grep -qx baseline "$2/complete"
        grep -qx enabled "$3/complete"
        grep -qx disabled "$4/complete"
        cmp "$2/legacy" "$3/legacy"
        cmp "$2/abi.log" "$3/compat.log"
        symbols "$5" "$2"
        symbols "$6" "$3"
        symbols "$7" "$4"
        for dir in "$3" "$4"; do
            cmp "$2/abi.log" "$dir/abi.log"
            cmp "$2/exports" "$dir/exports"
            cmp "$2/regression" "$dir/regression"
            for name in $normal; do cmp "$2/$name.seq" "$dir/$name.seq"; done
        done
        echo "PASS: passwd/group traces, regression, exports and legacy probe"
        ;;
    *) usage ;;
esac
