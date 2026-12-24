/*
Copyright (C) 2026 Treefall Sound

This program is free software; you can redistribute it and/or modify
it under the terms of the GNU Lesser General Public License as published by
the Free Software Foundation; either version 2.1 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU Lesser General Public License for more details.

*/

/*
    CoreAudio workgroup membership for client realtime threads: the kernel then
    schedules them against the same deadline as the device's IO thread. The state
    is thread-local, and a thread can only join for itself.
*/

#ifndef __JackWorkgroup__
#define __JackWorkgroup__

#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

/*!
\brief Join the calling thread to the workgroup of device_id. It must already be realtime.

\return 0 on success. On failure the thread keeps the scheduling it had.
*/
int JackWorkgroupJoinSelfForDevice(uint32_t device_id);

/*!
\brief Leave the workgroup, if any. Required before the thread ends: macOS aborts the process otherwise.
*/
void JackWorkgroupLeaveSelf(void);

#ifdef __cplusplus
}
#endif

#endif
