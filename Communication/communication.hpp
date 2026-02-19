#pragma once

#include <Windows.h>

#define IO_GET_MODULEBASE CTL_CODE(FILE_DEVICE_UNKNOWN, 0x666, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)

#define IO_REQ_READ CTL_CODE(FILE_DEVICE_UNKNOWN, 0x667, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)

#define IO_REQ_WRITE CTL_CODE(FILE_DEVICE_UNKNOWN, 0x668, METHOD_BUFFERED, FILE_SPECIAL_ACCESS)

typedef struct _KERNEL_BASE_REQUEST
{
	ULONG ProcessID;
	PVOID ModuleBaseBuffer;
}KERNEL_BASE_REQUEST, * PKERNEL_BASE_REQUEST;

typedef struct _KERNEL_READ_REQUEST
{
	ULONG ProcessID;
	ULONGLONG Address;
	PVOID pBuffer;
	SIZE_T Size;
}KERNEL_READ_REQUEST, * PKERNEL_READ_REQUEST;

typedef struct _KERNEL_WRITE_REQUEST
{
	ULONG ProcessID;
	ULONGLONG Address;
	PVOID pBuffer;
	SIZE_T Size;
}KERNEL_WRITE_REQUEST, * PKERNEL_WRITE_REQUEST;

class KernelInterface
{
public:
	HANDLE hDriver;

	KernelInterface(LPCSTR RegistryPath) {
		hDriver = CreateFileA(RegistryPath, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, 0, OPEN_EXISTING, 0, 0);
	}

	ULONGLONG get_module_base(ULONG ProcessID)
	{
		if (hDriver == INVALID_HANDLE_VALUE)
			return 0;

		ULONGLONG Buffer;
		
		_KERNEL_BASE_REQUEST request;
		request.ProcessID = ProcessID;
		request.ModuleBaseBuffer = &Buffer;

		if (DeviceIoControl(hDriver, IO_GET_MODULEBASE, &request, sizeof(request), &request, sizeof(request), 0, 0))
		{
			return Buffer;
		}

		return Buffer;
	}

	template <typename type>
	type ReadVirtualMemory(ULONG ProcessID, ULONGLONG ReadAddress, SIZE_T Size)
	{
		if (hDriver == INVALID_HANDLE_VALUE)
			return 0;

		type Buffer;

		_KERNEL_READ_REQUEST request;
		request.ProcessID = ProcessID;
		request.Address = ReadAddress;
		request.Size = Size;
		request.pBuffer = &Buffer;

		if (DeviceIoControl(hDriver, IO_REQ_READ, &request, sizeof(request), &request, sizeof(request), 0, 0))
		{
			return Buffer;
		}

		return Buffer;
	}

	template <typename type>
	bool WriteVirtualMemory(ULONG ProcessID, ULONGLONG WriteAddress, type WriteBytes, SIZE_T Size)
	{
		if (hDriver == INVALID_HANDLE_VALUE)
			return 0;

		_KERNEL_WRITE_REQUEST request;
		request.ProcessID = ProcessID;
		request.Address = WriteAddress;
		request.Size = Size;
		request.pBuffer = &WriteBytes;

		DWORD out;

		if (DeviceIoControl(hDriver, IO_REQ_WRITE, &request, sizeof(request), 0, 0, &out, 0))
		{
			return false;
		}

		return true;
	}
};