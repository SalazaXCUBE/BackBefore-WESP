/*++

Module Name:

    driver.c

Abstract:

    This file contains the driver entry points and callbacks.

Environment:

    Kernel-mode Driver Framework

--*/

#include "driver.h"
//#include "driver.tmh"
#include "ntddk.h"

#ifdef ALLOC_PRAGMA
#pragma alloc_text (INIT, DriverEntry)
#pragma alloc_text (PAGE, PatchTOPGEvtDeviceAdd)
#pragma alloc_text (PAGE, PatchTOPGEvtDriverContextCleanup)
#endif

#define EPROCESS_ACTIVE_PROCESS_LINKS_OFFSET 0x448
void CreateProcesssNotifyEx(
    _In_ PEPROCESS process,
    _In_ HANDLE pid,
    _Inout_opt_ PPS_CREATE_NOTIFY_INFO CreationInfo
);
static PLIST_ENTRY GetActiveProcessLinks(_In_ PEPROCESS Process);
void DriverUnload(_In_ PDRIVER_OBJECT DriverOb);
BOOLEAN IntegrityCheck(_In_ PEPROCESS procces);
///////////////////////////////////////////////////////////////////////////////////////////////////
NTSTATUS
DriverEntry(
    _In_ PDRIVER_OBJECT  DriverObj,
    _In_ PUNICODE_STRING RegistryPath
)
{
    /*++

    Routine Description:
        DriverEntry initializes the driver and is the first routine called by the
        system after the driver is loaded. DriverEntry specifies the other entry
        points in the function driver, such as EvtDevice and DriverUnload.

    Parameters Description:

        DriverObject - represents the instance of the function driver that is loaded
        into memory. DriverEntry must initialize members of DriverObject before it
        returns to the caller. DriverObject is allocated by the system before the
        driver is loaded, and it is released by the system after the system unloads
        the function driver from memory.

        RegistryPath - represents the driver specific path in the Registry.
        The function driver can use the path to store driver related data between
        reboots. The path does not store hardware instance specific data.

    Return Value:

        STATUS_SUCCESS if successful,
        STATUS_UNSUCCESSFUL otherwise.

    --*/
    DbgPrintEx(
        DPFLTR_IHVDRIVER_ID,
        DPFLTR_ERROR_LEVEL,
        "PacthTOP-G: DriverEntry reached!\n"
    );
    UNREFERENCED_PARAMETER(RegistryPath);
    DriverObj->DriverUnload = DriverUnload;
    NTSTATUS status = PsSetCreateProcessNotifyRoutineEx(
        CreateProcesssNotifyEx,
        FALSE
    );
    DbgPrintEx(
        DPFLTR_IHVDRIVER_ID,
        DPFLTR_ERROR_LEVEL,
        "kernel callback Registration status : 0x % 08X\n",
        status
    );
    DbgPrint("MYDRIVER: 3 - Registration status: 0x%08X\n", status);
    if (!NT_SUCCESS(status)) {
        DbgPrintEx(
            DPFLTR_IHVDRIVER_ID,
            DPFLTR_ERROR_LEVEL,
            "[!] Registration failed: 0x%X\n",
            status
        );
        return status;
    }
    DbgPrintEx(
        DPFLTR_IHVDRIVER_ID,
        DPFLTR_ERROR_LEVEL,
        "[+] kernel callback registered successfully\n"
    );
    return STATUS_SUCCESS;
}
//{
//    WDF_DRIVER_CONFIG config;
//    NTSTATUS status;
//    WDF_OBJECT_ATTRIBUTES attributes;
//
//    //
//    // Initialize WPP Tracing
//    //
//    WPP_INIT_TRACING(DriverObject, RegistryPath);
//
//    TraceEvents(TRACE_LEVEL_INFORMATION, TRACE_DRIVER, "%!FUNC! Entry");
//
//    //
//    // Register a cleanup callback so that we can call WPP_CLEANUP when
//    // the framework driver object is deleted during driver unload.
//    //
//    WDF_OBJECT_ATTRIBUTES_INIT(&attributes);
//    attributes.EvtCleanupCallback = PatchTOPGEvtDriverContextCleanup;
//
//    WDF_DRIVER_CONFIG_INIT(&config,
//                           PatchTOPGEvtDeviceAdd
//                           );
//
//    status = WdfDriverCreate(DriverObject,
//                             RegistryPath,
//                             &attributes,
//                             &config,
//                             WDF_NO_HANDLE
//                             );
//
//    if (!NT_SUCCESS(status)) {
//        TraceEvents(TRACE_LEVEL_ERROR, TRACE_DRIVER, "WdfDriverCreate failed %!STATUS!", status);
//        WPP_CLEANUP(DriverObject);
//        return status;
//    }
//
//    TraceEvents(TRACE_LEVEL_INFORMATION, TRACE_DRIVER, "%!FUNC! Exit");
//
//    return status;
//}

////////////////////////////////////////////////////////////////////////////////////////////////////

//NTSTATUS
//PatchTOPGEvtDeviceAdd(
//    _In_    WDFDRIVER       Driver,
//    _Inout_ PWDFDEVICE_INIT DeviceInit
//    )
///*++
//Routine Description:
//
//    EvtDeviceAdd is called by the framework in response to AddDevice
//    call from the PnP manager. We create and initialize a device object to
//    represent a new instance of the device.
//
//Arguments:
//
//    Driver - Handle to a framework driver object created in DriverEntry
//
//    DeviceInit - Pointer to a framework-allocated WDFDEVICE_INIT structure.
//
//Return Value:
//
//    NTSTATUS
//
//--*/
//{
//    NTSTATUS status;
//
//    UNREFERENCED_PARAMETER(Driver);
//
//    PAGED_CODE();
//
//    TraceEvents(TRACE_LEVEL_INFORMATION, TRACE_DRIVER, "%!FUNC! Entry");
//
//    status = PatchTOPGCreateDevice(DeviceInit);
//
//    TraceEvents(TRACE_LEVEL_INFORMATION, TRACE_DRIVER, "%!FUNC! Exit");
//
//    return status;
//}
//
//VOID
//PatchTOPGEvtDriverContextCleanup(
//    _In_ WDFOBJECT DriverObject
//    )
///*++
//Routine Description:
//
//    Free all the resources allocated in DriverEntry.
//
//Arguments:
//
//    DriverObject - handle to a WDF Driver object.
//
//Return Value:
//
//    VOID.
//
//--*/
//{
//    UNREFERENCED_PARAMETER(DriverObject);
//
//    PAGED_CODE();
//
//    TraceEvents(TRACE_LEVEL_INFORMATION, TRACE_DRIVER, "%!FUNC! Entry");
//
//    //
//    // Stop WPP Tracing
//    //
//    WPP_CLEANUP(WdfDriverWdmGetDriverObject((WDFDRIVER)DriverObject));
//}


static PLIST_ENTRY GetActiveProcessLinks(_In_ PEPROCESS Process)
{
    return (PLIST_ENTRY)((PUCHAR)Process + EPROCESS_ACTIVE_PROCESS_LINKS_OFFSET);
}
void CreateProcesssNotifyEx(
    _In_ PEPROCESS process,
    _In_ HANDLE pid,
    _Inout_opt_ PPS_CREATE_NOTIFY_INFO CreationInfo
) {
    UNREFERENCED_PARAMETER(process);
    if (CreationInfo != NULL) {
        /*    DbgPrint("\t\t[i] ImageFile=%wZ \n\t\tpid=0x%p\n\t\tCommandLine=%wZ",
                CreationInfo->ImageFileName,
                pid,
                CreationInfo->CommandLine
            );*/
        DbgPrintEx(
            DPFLTR_IHVDRIVER_ID,
            DPFLTR_ERROR_LEVEL,
            "[+] PROCESS CREATED | PID: %p\n", pid
        );
        if (CreationInfo->ImageFileName != NULL)
        {
            DbgPrintEx(
                DPFLTR_IHVDRIVER_ID,
                DPFLTR_ERROR_LEVEL,
                "[IMAGE] %wZ\n",
                CreationInfo->ImageFileName
            );
        }

        if (CreationInfo->CommandLine != NULL)
        {
            DbgPrintEx(
                DPFLTR_IHVDRIVER_ID,
                DPFLTR_ERROR_LEVEL,
                "[COMMAND] %wZ\n",
                CreationInfo->CommandLine
            );
        }
    }
    else {
        DbgPrintEx(
            DPFLTR_IHVDRIVER_ID,
            DPFLTR_ERROR_LEVEL, 
            "\n[!]No CREATE_NOTIFY_INFO Found (terminating) \n [i]Running IntegrityCheck...");
        IntegrityCheck(process);
        //LIST_ENTRY le = GetActiveProcessLinks(process);
    }
}
void DriverUnload(
    _In_ PDRIVER_OBJECT DriverOb
    ) {
    UNREFERENCED_PARAMETER(DriverOb);
    PsSetCreateProcessNotifyRoutineEx(CreateProcesssNotifyEx, TRUE);
}

BOOLEAN IntegrityCheck(_In_ PEPROCESS procces) {
    //LIST_ENTRY le = GetActiveProcessLinks(process);
    /*   +0x000 Flink        : Ptr64 _LIST_ENTRY
     *   +0x008 Blink        : Ptr64 _LIST_ENTRY
     */
    //PULONG_PTR flink = (PULONG_PTR)
    PUCHAR ProcessAddr =(PUCHAR) procces;
    PULONG_PTR Flink = (PULONG_PTR)(ProcessAddr + EPROCESS_ACTIVE_PROCESS_LINKS_OFFSET);
    PULONG_PTR Blink = (PULONG_PTR)(ProcessAddr + EPROCESS_ACTIVE_PROCESS_LINKS_OFFSET + 0x8);
    ULONG_PTR CurrentListEntry =(ULONG_PTR) Flink;
    BOOLEAN Corrupted = FALSE;
    if (MmIsAddressValid(Flink) && MmIsAddressValid(Blink)) {
        ULONG_PTR FlinkValue = (ULONG_PTR)*Flink;
        ULONG_PTR BlinkValue = (ULONG_PTR)*Blink;


        PULONG_PTR FlinkBlink = (PULONG_PTR)(FlinkValue + 0x8);
        PULONG_PTR BlinkFlink = (PULONG_PTR)(BlinkValue + 0x0);

        if (MmIsAddressValid(FlinkBlink)) {
            ULONG_PTR FlinkBlinkValue = (ULONG_PTR)*FlinkBlink;
            DbgPrintEx(
                DPFLTR_IHVDRIVER_ID,
                DPFLTR_ERROR_LEVEL,
                "\texpected *FlinkBlink 0x%p\n", (PVOID)CurrentListEntry);
            DbgPrintEx(
                DPFLTR_IHVDRIVER_ID,
                DPFLTR_ERROR_LEVEL,
                "\tactual   *FlinkBlink 0x%p\n", (PVOID)FlinkBlinkValue);
            if (FlinkBlinkValue != CurrentListEntry) {
                DbgPrintEx(
                    DPFLTR_IHVDRIVER_ID,
                    DPFLTR_ERROR_LEVEL,
                    "\t\t[!]Corruption Detected!!\n");
                Corrupted = TRUE;
            }
            else {
                DbgPrintEx(
                    DPFLTR_IHVDRIVER_ID,
                    DPFLTR_ERROR_LEVEL,
                    "\t\tPassed-Intergrity-Check\n");
            }
        }
        if (MmIsAddressValid(BlinkFlink)) {
            ULONG_PTR BlinkFlinkValue = (ULONG_PTR)*BlinkFlink;
            DbgPrint("\texpected *BlinkFLink 0x%p\n", (PVOID)CurrentListEntry);
            DbgPrint("\tactual   *BlinkFlink 0x%p\n", (PVOID)BlinkFlinkValue);
            if (BlinkFlinkValue != CurrentListEntry) {
                DbgPrintEx(
                    DPFLTR_IHVDRIVER_ID,
                    DPFLTR_ERROR_LEVEL,
                    "\t\t[!]Corruption Detected!!\n");
                Corrupted = TRUE;
            }
            else {
                DbgPrintEx(
                    DPFLTR_IHVDRIVER_ID,
                    DPFLTR_ERROR_LEVEL,
                    "\t\tPassed-Intergrity-Check\n");
                
            }
        }

    }
    else {
        DbgPrintEx(
            DPFLTR_IHVDRIVER_ID,
            DPFLTR_ERROR_LEVEL,
            "\t[!!!] MmIsAddressValid(Flink) && MmIsAddressValid(Blink) FAILED!!!\n");
    }
    return Corrupted;

    

}
