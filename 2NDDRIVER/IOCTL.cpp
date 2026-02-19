#include "IOCTL.hpp"
#include "events.hpp"
#include "physicalrw.hpp"


NTSTATUS IoControl(PDEVICE_OBJECT DeviceObject, PIRP Irp)
{
	UNREFERENCED_PARAMETER(DeviceObject);
	NTSTATUS status = STATUS_UNSUCCESSFUL;
	ULONG ByteIO = 0;

	PIO_STACK_LOCATION stack = IoGetCurrentIrpStackLocation(Irp);

	ULONG ControlCode = stack->Parameters.DeviceIoControl.IoControlCode;

	if (ControlCode == IO_REQ_READ)
	{
		PKERNEL_READ_REQUEST ReadInput = (PKERNEL_READ_REQUEST)Irp->AssociatedIrp.SystemBuffer;
		physical::ReadProcessMemory(ReadInput->ProcessID, ReadInput->Address, (ULONGLONG)ReadInput->pBuffer, ReadInput->Size, NULL);
		status = STATUS_SUCCESS;
		ByteIO = sizeof(KERNEL_READ_REQUEST);
	}
	else if (ControlCode == IO_REQ_WRITE)
	{
		PKERNEL_WRITE_REQUEST WriteInput = (PKERNEL_WRITE_REQUEST)Irp->AssociatedIrp.SystemBuffer;
		physical::WriteProcessMemory(WriteInput->ProcessID, WriteInput->Address, (ULONGLONG)WriteInput->pBuffer, WriteInput->Size, NULL);
		status = STATUS_SUCCESS;
		ByteIO = sizeof(KERNEL_WRITE_REQUEST);
	}
	else if (ControlCode == IO_GET_MODULEBASE)
	{
		PKERNEL_BASE_REQUEST Input = (PKERNEL_BASE_REQUEST)Irp->AssociatedIrp.SystemBuffer;
		*(PVOID*)Input->ModuleBase = get_module_base((HANDLE)Input->ProcessID);

		status = STATUS_SUCCESS;
		ByteIO = sizeof(KERNEL_BASE_REQUEST);
	}
	else if (ControlCode == IO_GET_MODULESIZE)
	{
		PKERNEL_SIZE_REQUEST Input = (PKERNEL_SIZE_REQUEST)Irp->AssociatedIrp.SystemBuffer;
		*(PVOID*)Input->ModuleSize = get_module_size((HANDLE)Input->ProcessID, Input->ModuleName);

		status = STATUS_SUCCESS;
		ByteIO = sizeof(KERNEL_SIZE_REQUEST);
	}
	else
	{
		ByteIO = 0;
	}
	
	Irp->IoStatus.Status = status;
	Irp->IoStatus.Information = ByteIO;
	IoCompleteRequest(Irp, IO_NO_INCREMENT);

	return status;
}

NTSTATUS CreateCall(PDEVICE_OBJECT DeviceObject, PIRP Irp)
{
	UNREFERENCED_PARAMETER(DeviceObject);
	Irp->IoStatus.Status = STATUS_SUCCESS;
	Irp->IoStatus.Information = 0;

	IoCompleteRequest(Irp, IO_NO_INCREMENT);

	return STATUS_SUCCESS;
}

NTSTATUS CloseCall(PDEVICE_OBJECT DeviceObject, PIRP Irp)
{
	UNREFERENCED_PARAMETER(DeviceObject);
	Irp->IoStatus.Status = STATUS_SUCCESS;
	Irp->IoStatus.Information = 0;

	IoCompleteRequest(Irp, IO_NO_INCREMENT);

	return STATUS_SUCCESS;
}