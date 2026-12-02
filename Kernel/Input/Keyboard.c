#include <Drivers/VirtIo.h>
#include <Kernel/Input/Keyboard.h>

#include <string.h>

void KeyboardPoll(void) {

  for (int Idx = 0; Idx < VirtIoDeviceCount; Idx++) {
    VirtIoDevice *Device = VirtIoDevices[Idx];
    const char *Name = VirtIoDeviceToString(Device->DeviceId);

    if (strcmp(Name, "Input") == 0) {
      VirtIoInputPoll(Device);
    }
  }
}
