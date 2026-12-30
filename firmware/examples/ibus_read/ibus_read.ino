#include <IBusBM.h>

IBusBM IBusServo;
void setup() {
  Serial.begin(115200);
  IBusServo.begin(Serial);
  Serial.println("Start iBUS monitor");
}

void loop() {
 for (int i=0; i<8 ; i++) {
   Serial.print(IBusServo.readChannel(i));
   Serial.print(" ");
 }
  Serial.print(IBusServo.cnt_rec);
  Serial.println(" ");
  delay(10);
}
