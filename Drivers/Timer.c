#include <Drivers/Timer.h>
#include <Include/Linuxium.h>

#include <stddint.h>

#define TIMER_REG_CNTFRQ "c0, 0"
#define TIMER_REG_CNTP_CTL "c2, 1"
#define TIMER_REG_CNTP_CVAL "2"
#define TIMER_REG_CNTP_TVAL "c2, 0"
#define TIMER_REG_CNTPCT "0"

#define ReadTimerRegister32(Register)                                          \
  ({                                                                           \
    uint32_t _Value;                                                           \
    __asm__ volatile("mrc p15, 0, %0, c14, " Register : "=r"(_Value));         \
    _Value;                                                                    \
  })

#define ReadTimerRegister64(Register)                                          \
  ({                                                                           \
    uint64_t _Value;                                                           \
    __asm__ volatile("mrrc p15, " Register ", %0, %H0, c14" : "=r"(_Value));   \
    _Value;                                                                    \
  })

#define WriteTimerRegister32(Register, Value)                                  \
  ({                                                                           \
    __asm__ volatile("mcr p15, 0, %0, c14, " Register::"r"(Value));            \
    ISB();                                                                     \
  })

#define WriteTimerRegister64(Register, Value)                                  \
  ({                                                                           \
    __asm__ volatile("mcrr p15, " Register ", %0, %H0, c14" ::"r"(Value));     \
    ISB();                                                                     \
  })

static inline void ISB(void) { __asm__ volatile("isb" ::: "memory"); }

static uint32_t CntFrq;

static uint32_t ReadCntFrq(void) {
  uint32_t _CntFrq;

  _CntFrq = ReadTimerRegister32(TIMER_REG_CNTFRQ);
  return _CntFrq;
}

int InitializeTimer() {
  CntFrq = ReadCntFrq();

  if (CntFrq == 0) {
    return LinuxiumFail;
  }

  // i hate cpu designers

  return LinuxiumOk;
}
