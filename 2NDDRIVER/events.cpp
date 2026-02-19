#include "events.hpp"
#include "definitions.hpp"



NTSTATUS KernelReadVirtualMemory(PEPROCESS Process, PVOID SourceAddress, PVOID TargetAddress, SIZE_T Size)
{
	PSIZE_T Bytes = NULL;

	return MmCopyVirtualMemory(Process, SourceAddress, PsGetCurrentProcess(), 
		TargetAddress, Size, KernelMode, Bytes);
}

NTSTATUS KernelWriteVirtualMemory(PEPROCESS Process, PVOID SourceAddress, PVOID TargetAddress, SIZE_T Size)
{
	PSIZE_T Bytes = NULL;

	return MmCopyVirtualMemory(PsGetCurrentProcess(), SourceAddress, Process,
		TargetAddress, Size, KernelMode, Bytes);
}


PVOID get_module_base(HANDLE pid)
{
	if (!pid)
		return 0;
	
	__try {
		PEPROCESS process_info;
		if (PsLookupProcessByProcessId(pid, &process_info) == STATUS_SUCCESS)
		{
			//DbgPrintEx(0, 0, "found");
			return PsGetProcessSectionBaseAddress(process_info);
		}
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		//status = GetExceptionCode(); // capture the actual failure reason
		return 0;
	}

	return 0;
}

PVOID get_module_size(HANDLE pid, const char* module_name)
{
	if (!pid || !module_name)
		return 0;

	__try {
		PVOID size = 0;
		ANSI_STRING AS;
		UNICODE_STRING ModuleName;

		RtlInitAnsiString(&AS, module_name);
		RtlAnsiStringToUnicodeString(&ModuleName, &AS, TRUE);

		PEPROCESS process;
		if (PsLookupProcessByProcessId(pid, &process) != STATUS_SUCCESS){
			RtlFreeUnicodeString(&ModuleName);
			return 0;
		}
		if (!process){
			RtlFreeUnicodeString(&ModuleName);
			return 0;
		}

		PPEB pPeb = PsGetProcessPeb(process);
		if (!pPeb){
			RtlFreeUnicodeString(&ModuleName);
			return 0;
		}

		KAPC_STATE state;
		KeStackAttachProcess(process, &state);

		PPEB_LDR_DATA pLdr = (PPEB_LDR_DATA)pPeb->Ldr;
		if (!pLdr) {
			RtlFreeUnicodeString(&ModuleName);
			KeUnstackDetachProcess(&state);
			return 0;
		}


		for (PLIST_ENTRY list = (PLIST_ENTRY)pLdr->ModuleListLoadOrder.Flink; list != &pLdr->ModuleListLoadOrder; list = (PLIST_ENTRY)list->Flink)
		{
			PLDR_DATA_TABLE_ENTRY pEntry = CONTAINING_RECORD(list, LDR_DATA_TABLE_ENTRY, InLoadOrderModuleList);

			if (RtlCompareUnicodeString(&pEntry->BaseDllName, &ModuleName, TRUE) == 0) //EQUAL
			{
				ULONG64 baseAddress = (ULONG64)pEntry->DllBase;
				ULONG64 ModuleSize = (ULONG64)pEntry->SizeOfImage;
				size = (PVOID)ModuleSize;
				RtlFreeUnicodeString(&ModuleName);
				KeUnstackDetachProcess(&state);
				return size;
			}
		}

		RtlFreeUnicodeString(&ModuleName);
		KeUnstackDetachProcess(&state);
		return 0;
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		//status = GetExceptionCode(); // capture the actual failure reason
		return 0;
	}
}