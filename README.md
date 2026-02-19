# RWDriver

Windows driver supplying functionalities for interacting with usermode processes.

## How to build

You need:

[Windows Driver Kit](https://learn.microsoft.com/en-us/windows-hardware/drivers/download-the-wdk)

[Visual Studio](https://visualstudio.microsoft.com/pl/downloads/)

Build the project in Release configuration and start the driver via Windows SC manager.

## Docs

This driver uses [IOCTL](https://learn.microsoft.com/en-us/windows/win32/devio/device-input-and-output-control-ioctl-) for communication with the usermode module.

The supplied functionalities include: 
- **Reading usermode process's memory**
- **Writing usermode process's memory**
- **Getting usermode process's main module's base address**
- **Getting usermode process's main module's size**

To avoid calls to MmCopyVirtualMemory(that can be detected to be manipulating memory in a protected process), this driver parses the virtual memory addresses into physical addresses allowing us to call MmCopyMemory instead.

Project includes an example for calling the driver using IOCTL from usermode.
