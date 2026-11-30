#include <Drivers/Gic.h>
#include <Kernel/Interrupts/Irq.h>

int IrqRegister(int Number, IrqHandler Handler) {
  if (GicDisableInterrupt(Number) == LinuxiumFail) {
    return LinuxiumFail;
  }

  if (GicRegisterHandler(0, Number, Handler, NULL) == LinuxiumFail) {
    return LinuxiumFail;
  }

  return GicEnableInterrupt(Number);
}

uint32_t IrqGetAcknowledgeValue(void) { return GicAcknowledgeInterrupt(); }

int IrqEndInterrupt(uint32_t AcknowledgeValue) {
  GicEndInterrupt(AcknowledgeValue);
  return LinuxiumOk;
}
