#include <iostream>
#include <Windows.h>
#include <TlHelp32.h>
#include "communication.hpp"

struct HandleDisposer
{
	using pointer = HANDLE;
	void operator()(HANDLE handle) const
	{
		if (handle != NULL || handle != INVALID_HANDLE_VALUE)
		{
			CloseHandle(handle);
		}
	}
};
using unique_handle = std::unique_ptr<HANDLE, HandleDisposer>;

std::uint32_t get_process_id(std::string_view process_name)
{
	PROCESSENTRY32 processentry;
	const unique_handle snapshot_handle(CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, NULL));

	if (snapshot_handle.get() == INVALID_HANDLE_VALUE)
		return NULL;

	processentry.dwSize = sizeof(MODULEENTRY32);

	while (Process32Next(snapshot_handle.get(), &processentry) == TRUE)
	{
		if (process_name.compare(processentry.szExeFile) == NULL)
		{
			return processentry.th32ProcessID;
		}
	}
	return NULL;
}



int main()
{
    KernelInterface kinterface = KernelInterface("\\\\.\\nvssdka");

    
    ULONGLONG localbase = kinterface.get_module_base(GetCurrentProcessId());
    ULONG readlocal = kinterface.ReadVirtualMemory<ULONG>(GetCurrentProcessId(), localbase + 0x1000, sizeof(ULONG));

	//ULONGLONG localbase = kinterface.get_module_base(get_process_id("SquadGame.exe"));
	//ULONGLONG readlocal = kinterface.ReadVirtualMemory<ULONGLONG>(get_process_id("SquadGame.exe"), localbase + 0x735B820, sizeof(ULONGLONG));

    std::cout << "Local basemodule: " << std::hex << localbase << std::endl;
    std::cout << "Local read: " << std::hex << readlocal << std::endl;

    Sleep(5000);
    return 0;
}


