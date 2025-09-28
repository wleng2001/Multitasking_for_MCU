#include "Multitasking.h"

unsigned long tenPartOfSecond(){
  return millis()/100;
}

Multitasking mT(tenPartOfSecond);

void firstSerial(){
  Serial.println("first");
}

void secondSerial(){
  Serial.println("second");
}

void thirdSerial(){
  Serial.println("third");
}

void fourthSerial(){
  Serial.println("fourth");
  digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}


void turnOffFirstSerial(){
  mT.setProcessStatus(0, firstSerial);
  mT.setProcessStatus(0, secondSerial);
  mT.setProcessStatus(0, turnOffFirstSerial);
  mT.setProcessInterval(50, fourthSerial);
  Serial.println("Turn off processes");
}

void setup() {
  Serial.begin(115200);
  mT.delay(30);
  mT.addProcess(1, 10, firstSerial);
  Serial.println("First process number: 0x"+String((uintptr_t)firstSerial, HEX));
  mT.addProcess(1, 6, secondSerial);
  Serial.println("Second process number: 0x"+String((uintptr_t)secondSerial, HEX));
  mT.addProcess(1, 5, thirdSerial);
  pinMode(LED_BUILTIN, OUTPUT);
  mT.addProcess(1, 2, fourthSerial);
  mT.addProcess(1, 100, turnOffFirstSerial);
  mT.delay(20);
  Serial.println("ThirdProcess status: "+String(mT.readProcessStatus(thirdSerial)));
  mT.removeProcess(thirdSerial);
  Serial.println("ThirdProcess status: "+String(mT.readProcessStatus(thirdSerial)));

}

void loop() {
  mT.run();
}
