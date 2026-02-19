#include "driver.hpp"
#include "events.hpp"
#include "IOCTL.hpp"

PDEVICE_OBJECT pDeviceObject;
UNICODE_STRING dev, dos;

NTSTATUS DriverEntry(PDRIVER_OBJECT pDriverObject, PUNICODE_STRING pRegistryPath)
{
	UNREFERENCED_PARAMETER(pRegistryPath);
	pDriverObject->DriverUnload = (PDRIVER_UNLOAD)UnloadDriver;

	RtlInitUnicodeString(&dev, L"\\Device\\nvssdka");
	RtlInitUnicodeString(&dos, L"\\DosDevices\\nvssdka");

	if (IoCreateDevice(pDriverObject, 0, &dev, FILE_DEVICE_UNKNOWN, FILE_DEVICE_SECURE_OPEN, FALSE, &pDeviceObject) == STATUS_SUCCESS)
	{
		IoCreateSymbolicLink(&dos, &dev);

		pDriverObject->MajorFunction[IRP_MJ_CREATE] = CreateCall;
		pDriverObject->MajorFunction[IRP_MJ_CLOSE] = CloseCall;
		pDriverObject->MajorFunction[IRP_MJ_DEVICE_CONTROL] = IoControl;

		pDeviceObject->Flags |= DO_DIRECT_IO;
		pDeviceObject->Flags &= ~DO_DEVICE_INITIALIZING;
	}



	return STATUS_SUCCESS;
}

NTSTATUS UnloadDriver(PDRIVER_OBJECT pDriverObject)
{
	UNREFERENCED_PARAMETER(pDriverObject);
	

	if (pDeviceObject != NULL)
	{
		IoDeleteDevice(pDriverObject->DeviceObject);
	}
	IoDeleteSymbolicLink(&dos);

	return STATUS_SUCCESS;
}


