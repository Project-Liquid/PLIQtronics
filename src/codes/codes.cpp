#include "codes.h"
#include <Arduino.h>

void Status::setStatus(int status) {
    this->statuscode = status;
}
int  Status::getStatus(){
    return this->statuscode;
}
void Status::printStatusln(Stream& serial){
    if (!serial) return;
    serial.println(this->statuscode);
}
void Status::printStatus(Stream& serial){
    if (!serial) return;
    serial.print(this->statuscode);
}
