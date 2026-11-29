#include <Kernel/MemoryManagent/pMemory.h>

#include <stddef.h>
#include <string.h>

static uint8_t Bitmap[BitmapSize] = {0};
static void *HeapStart = &_HeapStart;
static void *HeapEnd = &_HeapEnd;

static bool IsPageUsed(size_t Page) {
  return Bitmap[Page / 8] & (1 << (Page % 8));
}

static void SetPageUsed(size_t Page, bool Used) {
  if (Used) {
    Bitmap[Page / 8] |= (1 << (Page % 8));
  } else {
    Bitmap[Page / 8] &= ~(1 << (Page % 8));
  }
}

void *_Malloc(size_t Size) {
  if (Size == 0)
    return NULL;

  size_t TotalSize = Size + sizeof(uint32_t);
  if (TotalSize < Size)
    return NULL;

  size_t RequiredPages = (TotalSize + PageSize - 1) / PageSize;
  size_t StartPage = 0;
  size_t GainedPages = 0;

  for (size_t Idx = 0; Idx < BitmapSize * 8; Idx++) {
    if (!IsPageUsed(Idx)) {
      if (GainedPages == 0)
        StartPage = Idx;

      GainedPages++;

      if (GainedPages == RequiredPages) {
        for (size_t Jdx = 0; Jdx < RequiredPages; Jdx++)
          SetPageUsed(StartPage + Jdx, true);

        uint8_t *Pointer = (uint8_t *)HeapStart + StartPage * PageSize;
        *(uint32_t *)Pointer = RequiredPages;

        void *Result = Pointer + sizeof(uint32_t);
        memset(Result, 0, Size);
        return Result;
      }
    } else {
      GainedPages = 0;
    }
  }

  return NULL;
}

void _Free(void *Pointer) {
  if (Pointer == NULL) {
    return;
  }

  uint8_t *Address = Pointer;

  if (Address < (uint8_t *)HeapStart + sizeof(uint32_t) ||
      Address >= (uint8_t *)HeapEnd) {
    return;
  }

  uint8_t *Header = Address - sizeof(uint32_t);
  size_t StartPage = (size_t)(Header - (uint8_t *)HeapStart) / PageSize;
  size_t PageCount = *(uint32_t *)Header;
  size_t HeapTotalPages =
      ((uint8_t *)HeapEnd - (uint8_t *)HeapStart) / PageSize;

  if (PageCount == 0 || StartPage >= HeapTotalPages ||
      PageCount > HeapTotalPages - StartPage)
    return;

  for (size_t Idx = 0; Idx < PageCount; Idx++) {
    SetPageUsed(StartPage + Idx, false);
  }
}
