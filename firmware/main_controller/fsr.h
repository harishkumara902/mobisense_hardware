#ifndef MOBISENSE_FSR_H
#define MOBISENSE_FSR_H

#include <Arduino.h>

enum class SupportLoadState {
  NoLoad,
  NormalLoad,
  HighLoad
};

struct FsrReading {
  int raw;
  float normalized;
  SupportLoadState loadState;
};

class FsrSensor {
 public:
  void begin();
  FsrReading read();

 private:
  SupportLoadState classify_(int raw) const;
};

#endif
