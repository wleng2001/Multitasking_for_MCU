# Multitasking_for_MCU
## Introduction
It's simple library to manage process on MCU. It's programming in C++ and tested in arduino IDE.
## Available methods
```cpp
bool addProcess(bool enabled, unsigned long runInterval, void (*function)()); //if process is corrected written to object return true
bool setProcessStatus(bool enabled, void (*function)());
bool setProcessInterval(unsigned long runInterval, void (*function)());
bool removeProcess(void (*function)());
bool readProcessStatus(void (*function)());
void delay(unsigned long time);
```
## Initialize object
When you create new object of the library you must give pointer to function, which measure time. In arduino IDE it can be *millis* fucntion.
```cpp
Multitasking mT(millis);
```
