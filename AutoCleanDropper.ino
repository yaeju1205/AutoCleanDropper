// Last editing 10/27 (정선우)
//
// OSSW Debug 1 팀 (오소리나리)
// 팀원들과 심사를 위한 comment(주석)
//
//
// p5js 만지는 사람에게
// 아두이노 Serial 통신 규격
//
// Baud Rate: 115200
//
// DISTANCE: (float)          초음파 센서가 탐지한 거리 입니다 (unit. cm)
// RAINFALL: (unsigned int)   가변 저항의 값입니다 (unit. 0~100)
// OPEN:                      하수구가 열리는 신호입니다
//
//
// usage in java script
// ```js
// const serial_data = ... // 시리얼 통신에서 값을 가져옵니다 (line 당)
//
// if (serial_data.startsWith("DISTANCE:")) {
//   const distance = Number(serial_data.substring(8));
//   console.log(`DISTANCE: ${distance}`)
// }
//
// if (serial_data.startsWith("RAINFALL:")) {
//   const rainfall = Number(serial_data.substring(8));
//   console.log(`RAINFALL: ${rainfall}`)
// }
//
// if (serial_data.startsWith("OPEN:")) {
//   console.log("OPEN")
// }
// ```

#include <Servo.h>

#define TRIG_PIN 2
#define ECHO_PIN 3
#define BUTTON_PIN 4
#define SERVO_PIN 6
#define R_PIN 9
#define G_PIN 10
#define B_PIN 11
#define POT_PIN A0

Servo gate;

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  pinMode(R_PIN, OUTPUT);
  pinMode(G_PIN, OUTPUT);
  pinMode(B_PIN, OUTPUT);

  digitalWrite(TRIG_PIN, LOW);

  gate.attach(SERVO_PIN);
  gate.write(0);
}

unsigned int loop_count = 0;
unsigned int open_waited = 524;
unsigned int next_waited = open_waited;

unsigned int booted = 0;
unsigned int prev_button_pushed = 0;

void loop() {
  int button_pushed = !digitalRead(BUTTON_PIN);

  if (button_pushed)
  {
    if (prev_button_pushed)
    {
      return;
    }

    analogWrite(R_PIN, 0);
    analogWrite(G_PIN, 0);
    analogWrite(B_PIN, 0);

    booted = !booted;
  }

  prev_button_pushed = button_pushed;

  if (!booted)
  {
    return;
  }

  unsigned int rainfall_data = analogRead(POT_PIN);   // row data (0~1023)
  unsigned int rainfall = map(rainfall_data, 0, 1023, 0, 100); // data (0~100)

  Serial.print("RAINFALL:");
  Serial.println(rainfall);

  if (rainfall > 50)
  {
    gate.write(90);
    analogWrite(R_PIN, 255);
    analogWrite(G_PIN, 0);
    analogWrite(B_PIN, 0);

    Serial.println("OPEN:");

    return;
  }

  unsigned int count = loop_count++;

  if (count++ == 0)
  {
    digitalWrite(TRIG_PIN, LOW);
    return;
  }
  else if (count == 32)
  {
    digitalWrite(TRIG_PIN, HIGH);
    return;
  }
  else if (count < next_waited)
  {
    return;
  }

  loop_count = 0;

  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH);

  float distance = duration * 0.034 / 2; 

  Serial.print("DISTANCE:");
  Serial.println(distance);

  if (distance > 0 && distance < 10)
  {
    gate.write(90);
    analogWrite(R_PIN, 255);
    analogWrite(G_PIN, 0);
    analogWrite(B_PIN, 0);

    Serial.println("OPEN:");

    next_waited = open_waited;
  }
  else
  {
    gate.write(0);
    analogWrite(R_PIN, 0);
    analogWrite(G_PIN, 255);
    analogWrite(B_PIN, 0);

    Serial.println("CLOSE:");

    next_waited = 256;
  }
}
