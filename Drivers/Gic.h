#pragma once
#include <Include/Linuxium.h>

#include <stdint.h>

#define GicPriorityMinimum GicPriority12
#define GicPriorityMaximum GicPriority4

enum {
  GicPriority0 = 0x00,
  GicPriority1 = 0x10,
  GicPriority2 = 0x20,
  GicPriority3 = 0x30,
  GicPriority4 = 0x40,
  GicPriority5 = 0x50,
  GicPriority6 = 0x60,
  GicPriority7 = 0x70,
  GicPriority8 = 0x80,
  GicPriority9 = 0x90,
  GicPriority10 = 0xA0,
  GicPriority11 = 0xB0,
  GicPriority12 = 0xC0,
  GicPriority13 = 0xD0,
  GicPriority14 = 0xE0,
  GicPriority15 = 0xF0,
};

enum InterruptTriggerMode {
  InterruptTriggerEdge = 0,
  InterruptTriggerLevel = 1,
};

enum InterruptPolarity {
  InterruptPolarityHigh = 0,
  InterruptPolarityLow = 1,
};

typedef VoidVoidHanlder GicIrqHandler;

int InitializeGic(void);
int InitializeGicDist(void);
int InitializeGicCpu(void);

int GicRegisterHandler(unsigned int Vector, GicIrqHandler Handler,
                       void *Argument);
void GicEnableInterrupt(unsigned int Vector);
void GicDisableInterrupt(unsigned int Vector);
unsigned int GicAcknowledgeInterrupt(void);
void GicEndInterrupt(unsigned int Vector);
