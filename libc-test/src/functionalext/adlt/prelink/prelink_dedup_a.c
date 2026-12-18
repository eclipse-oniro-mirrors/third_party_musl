/*
* Copyright (C) 2026 Huawei Device Co., Ltd.
* Licensed under the Apache License, Version 2.0 (the "License");
* you may not use this file except in compliance with the License.
* You may obtain a copy of the License at
*
*	http://www.apache.org/licenses/LICENSE-2.0
*
* Unless required by applicable law or agreed to in writing, software
* distributed under the License is distributed on an "AS IS" BASIS,
* WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
* See the License for the specific language governing permissions and
* limitations under the License.
*/

/* First nDSO of the merged adlt library used by the prelink relro dedup test. */
int prelink_dedup_a(void)
{
	return 100;
}

int prelink_dedup_a_data = 1;

/*
 * Initialized function pointer: lands in .data.rel.ro, i.e. inside this
 * nDSO's own PT_GNU_RELRO sub-range, so the test can locate a page that the
 * loader must share from the relro cache. Must be const: a writable pointer
 * stays in .data and never enters RELRO.
 */
int (*const prelink_dedup_a_relro_ptr)(void) = prelink_dedup_a;

/*
 * Gives the merged library a PT_OHOS_RANDOMDATA segment so the randomdata
 * case is exercised for real. It is a common section, not part of this nDSO's
 * relro sub-range.
 */
__attribute__((section(".ohos.randomdata"), used))
unsigned char prelink_dedup_a_randomdata[32];
