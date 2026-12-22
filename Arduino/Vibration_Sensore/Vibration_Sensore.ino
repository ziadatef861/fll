#define Vibration_signal 2 
int Sensor_State = 0;

void setup() {
  pinMode(Vibration_signal, INPUT); 
  Serial.begin(9600); 
}
 
void loop() {
  Serial.print("Vibration status: ");
  Sensor_State = digitalRead(Vibration_signal);
  Serial.println(Sensor_State);


  if (Sensor_State == 1) {
    Serial.println("Sensing vibration");
  }
  else {
    Serial.println("No vibration");
  }
  delay(1000);
}