// OSSW Debug 1 팀 (오소리나리)A
// 팀원들과 심사를 위한 comment(주석)

#include <Servo.h>

#define TRIG_PIN 2
#define ECHO_PIN 3
#define SERVO_PIN 9
#define POT_PIN A0

Servo gate;

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, LOW);

  gate.attach(SERVO_PIN);
  gate.write(0);
}

unsigned long curr_micros = 0;

struct Schedule {
  unsigned long prev_micros = 0;

  unsigned long time() {
    return curr_micros - prev_micros;
  }

  unsigned long reset() {
    prev_micros = curr_micros;
  }
};

Schedule us_schedule;

void loop() {
  curr_micros = micros();

  if (us_schedule.time() < 8)
  {
    digitalWrite(TRIG_PIN, HIGH);
  }
  else if (us_schedule.time() > 16)
  {
    digitalWrite(TRIG_PIN, LOW);
    us_schedule.reset();

    long duration = pulseIn(ECHO_PIN, HIGH);

    float distance = duration * 0.034 / 2; 

    Serial.print("DISTANCE:");
    Serial.println(distance);

    if (distance > 0 && distance < 10)
    {
      gate.write(90);
    }
    else
    {
      gate.write(0);
    }
  }

  int rainfall = analogRead(POT_PIN);

  Serial.print("RAINFALL:");
  Serial.println(rainfall);
}
