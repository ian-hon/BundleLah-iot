// // // // https://github.com/adafruit/DHT-sensor-library
// // // // https://github.com/adafruit/Adafruit_Sensor
// // #include <stdlib.h>

// // const int MQ3_PIN = 34; // mq3 gas sensor
// // const int MOTION_SENSOR_PIN = 35; // PIR motion sensor

// // void setup() {
// //   Serial.begin(19200);

// //   // Setup sensor pins
// //   pinMode(MOTION_SENSOR_PIN, INPUT);
// //   // MQ3 is analog, no pinMode needed
// // }

// // void loop() {
// //   delay(500);

// //   // #region MQ3 and Motion Sensor section
// //   int gasValue = analogRead(MQ3_PIN);
// //   int motionDetected = digitalRead(MOTION_SENSOR_PIN);

// //   Serial.print("Gas Value: ");
// //   Serial.print(gasValue);
// //   Serial.print("\tMotion: ");
// //   Serial.println(motionDetected);
// //   // #endregion
// // }

// const  int sensor = 35; // signal pin of sensor to digital pin 5.
// int state = LOW;     
// int val = 0;

// void  setup() { // Void setup is ran only once after each powerup or reset of the Arduino  board.  
//   pinMode(sensor, INPUT); // PIR motion sensor is determined is an input here.  
//   Serial.begin(9600);      
// }

// void loop(){ // Void loop is ran over and  over and consists of the main program.
//   val = digitalRead(sensor);   
//   Serial.println(val);
//   if (val == HIGH) {
//     if (state == LOW) {
//       Serial.println("  Motion detected "); 
//       state = HIGH;
//     }
//   } 
//   else {
//     if (state == HIGH){
//       Serial.println("The action/ motion has stopped");
//       state = LOW;
//     }
//   }
// }
