#ifndef Multitasking_h
#define Multitasking_h

#include <map>
#include <Arduino.h>

class Multitasking{
  private:
    unsigned long (*timeMeasureFunc)();
    typedef struct{
      bool enabled;
      uint16_t time;
      unsigned long lastRun;
    }processParameters;

    std::map <void (*)(), processParameters> processes;
    uint8_t ProcessAmount = 0;
  public:
    Multitasking(unsigned long (*timeMeasureFunc)());
    void run();
    bool addProcess(bool enabled, unsigned long runInterval, void (*function)()); //if process is corrected written to object return true
    bool setProcessStatus(bool enabled, void (*function)());
    bool setProcessInterval(unsigned long runInterval, void (*function)());
    bool removeProcess(void (*function)());
    bool readProcessStatus(void (*function)());
    void delay(unsigned long time);
};

#endif