#include "Multitasking.h"

Multitasking::Multitasking(unsigned long (*timeMeasureFunc)()){
  this->timeMeasureFunc = timeMeasureFunc;
}

void Multitasking::run(){
  for(auto i : this->processes){
    if(i.second.enabled && ((unsigned long)i.second.time+i.second.lastRun)<=this->timeMeasureFunc()){
      i.first();
      this->processes[i.first].lastRun = this->timeMeasureFunc();
    }
  }
}

bool Multitasking::addProcess(bool enabled, unsigned long runInterval, void (*function)()){
  if(this->ProcessAmount==255){
    return false;
  }
  processParameters pP;
  pP.enabled = enabled;
  pP.lastRun = this->timeMeasureFunc();
  pP.time = runInterval;
  this->ProcessAmount++;
  this->processes[function] = pP;
  return true;
}

bool Multitasking::setProcessStatus(bool enabled, void (*function)()){
  auto p = this->processes.find(function);
  if(p!=this->processes.end()){
    p->second.enabled = enabled;
    p->second.lastRun = this->timeMeasureFunc();
    return true;
  }
  return false;
}

bool Multitasking::setProcessInterval(unsigned long runInterval, void (*function)()){
  auto p = this->processes.find(function);
  if(p!=this->processes.end()){
    p->second.time = runInterval;
    return true;
  }
  return false;
}

bool Multitasking::removeProcess(void (*function)()){
  auto p = this->processes.find(function);
  if(p!=this->processes.end()){
    this->processes.erase(function);
    return true;
  }
  return false;
}

bool Multitasking::readProcessStatus(void (*function)()){
  auto p = this->processes.find(function);
  if(p!=this->processes.end()){
    return p->second.enabled;
  }
  return false;
}

void Multitasking::delay(unsigned long time){
  unsigned long startTime= this->timeMeasureFunc();
  while(startTime+time>this->timeMeasureFunc()){
    this->run();
  }
}