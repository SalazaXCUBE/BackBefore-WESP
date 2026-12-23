/*++

Module Name:

    public.h

Abstract:

    This module contains the common declarations shared by driver
    and user applications.

Environment:

    user and kernel

--*/

//
// Define an Interface Guid so that apps can find the device and talk to it.
//

DEFINE_GUID (GUID_DEVINTERFACE_PatchTOPG,
    0xadd7a0bb,0x985b,0x4cf0,0x84,0xfc,0x94,0x97,0x8c,0xa1,0x63,0x62);
// {add7a0bb-985b-4cf0-84fc-94978ca16362}
