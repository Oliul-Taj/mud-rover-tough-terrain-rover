#include <IBusBM.h>
#include <Servo.h>

#include "math.h"
#define PI 3.1415926535897932384626433832795

IBusBM IBus; // IBus object
Servo claw_grip; // d10
Servo claw_pull; // d9

// Motor Driver Pin connections
int LMotorLpwm = 6;
int LMotorRpwm = 11;

int RMotorLpwm = 5;
int RMotorRpwm = 3;

// Variables in use
int ms1 = 0; // Motor 1 Speed
int ms2 = 0; // Motor 2 Speed
int pull = 0; // pull servo value (0-180)
int grip = 0; // grip servo value (0-180)

int button_channel = 0; // temporary value storage
bool failsafe_triggered = true; // failsafe is triggered when receiver loses connection with transmitter
bool switch_on = false; // an on of switch
bool receiver_disconnected = true; // whether receiver is connected with this microcontroller or not

// values sent by transmitter is between 1000 and 2000
// so by setting offset to 1500 we make the range -500 to +500, thus max value is 500
int input_max = 500; // max value provided by transmitter
int input_offset = 1500; // input offset of transmitter

// an counter which increases every time new data is received,
// used to detect receiver_disconnected
byte received_msg_cnt_last = 0;
byte received_msg_cnt_curr = 0;

// number of times to retry for new data
byte retry_count = 0;
byte max_retry = 10;

// temp variables to convert cartesian to polar coordinates
float x = 1; // range is -1.0 to 1.0
float y = 1; // range is -1.0 to 1.0
float r = 0; // range is 0.0 to 1.0
float phi = 0; // range is 0 to 2pi
float temp;

bool led = 0; // on board led value, led on pin 13
unsigned long led_last_blink = 0; // last time led was switched on/off
unsigned long led_blink_every = 100; // switch every ms

// returns -1.0 to 1.0 from 1000 to 2000
// used to normalize channel values
float normalize_channel(int channel) {
    return (float)((int) IBus.readChannel(channel) - input_offset) / input_max;
}

// motor speed control
// range is -255 to 255
// +255 means forward full speed
// -255 means backward full speed
void forward(int x, int y) {
    if (x == 0) {
        analogWrite(LMotorLpwm, 0);
        analogWrite(LMotorRpwm, 0);
    } else if (x > 0 && x < 256) {
        analogWrite(LMotorLpwm, 0);
        analogWrite(LMotorRpwm, x);
    } else if (x < 0 && x > -256) {
        analogWrite(LMotorLpwm, -x);
        analogWrite(LMotorRpwm, 0);
    }

    if (y == 0) {
        analogWrite(RMotorRpwm, 0);
        analogWrite(RMotorLpwm, 0);
    } else if (y > 0 && y < 256) {
        analogWrite(RMotorRpwm, 0);
        analogWrite(RMotorLpwm, y);
    } else if (y < 0 && y > -256) {
        analogWrite(RMotorRpwm, -y);
        analogWrite(RMotorLpwm, 0);
    }
}

void setup() {
    // increase pwm frequency (not used)
    // TCCR2B = TCCR2B & B11111000 | B00000010;
    // TCCR1B = TCCR1B & B11111000 | B00000010;

    // Setup IBus with no timer, means, we need to call IBus.loop() to get data
    // automatic update causes servos to twitch
    IBus.begin(Serial, IBUSBM_NOTIMER);

    // setup servos
    claw_pull.attach(9);
    claw_grip.attach(10);

    // setup motor drivers
    pinMode(LMotorLpwm, OUTPUT);
    pinMode(LMotorRpwm, OUTPUT);
    pinMode(RMotorLpwm, OUTPUT);
    pinMode(RMotorRpwm, OUTPUT);

    // setup led
    pinMode(13, OUTPUT);
}

void loop() {
    // try to get data
    retry_count = 0;
    while (retry_count < max_retry) {
        IBus.loop();
        // cnt_rec increases every time new data is received by microcontroller
        received_msg_cnt_curr = IBus.cnt_rec;
        receiver_disconnected = (received_msg_cnt_last == received_msg_cnt_curr);
        if (!receiver_disconnected)
            break; // new data is received, break while loop
        retry_count++;
        delay(5);
    }

    if (!receiver_disconnected) // if new data is received by microcontroller
    {

        button_channel = (int) IBus.readChannel(2); // temporary store it
        failsafe_triggered = (button_channel == 1000); // failsafe value is set to 1000 on transmitter, by user, can be changed
        switch_on = (button_channel == 1500); // if switch is turned of, 1500 is sent through channel 2, can't be changed

        // convert aux channel vaues (1000, 2000) to (0, 180), used by servos
        pull = constrain(map((int) IBus.readChannel(4), 1000, 2000, 0, 180), 0, 180);
        grip = constrain(map((int) IBus.readChannel(5), 1000, 2000, 0, 180), 0, 180);

        // convert aux channel values (1000, 2000) to (-1.0, 1.0)
        x = normalize_channel(3);
        y = normalize_channel(1);

        // convert cartesian (x, y) to polar (r, phi)
        if (x == 0 && y == 0) {
            r = 0;
            phi = 0;
        } else {
            // when x=1, y=1 r becomes 1.414, which is undesirable
            // so we transform from square grid valus to circular grid values
            // https://www.xarg.org/2017/07/how-to-map-a-square-to-a-circle/
            temp = x * sqrt(1 - y * y / 2);
            y = y * sqrt(1 - x * x / 2);
            x = temp;

            // convert to polar from cartesian
            r = sqrt(x * x + y * y);
            if (x == 0 && 0 < y) {
                phi = PI / 2;
            } else if (x == 0 && y < 0) {
                phi = PI * 3 / 2;
            } else if (x < 0) {
                phi = atan(y / x) + PI;
            } else if (y < 0) {
                phi = atan(y / x) + 2 * PI;
            } else {
                phi = atan(y / x);
            }
        }
        // motor speed is a function of (r, phi)
        ms1 = round(r * constrain(360 * sin(phi + PI / 4), -255, 255));
        ms2 = round(r * constrain(360 * sin(phi - PI / 4), -255, 255));
    }

    // check for errors
    if (receiver_disconnected || failsafe_triggered || !switch_on) {
        // receiver disconnected
        ms1 = 0;
        ms2 = 0;
        grip = 0;
        pull = 0;
    }

    // Status led blink speed set
    led_blink_every = 2000;
    if (!switch_on)
        led_blink_every = 1000;
    if (failsafe_triggered)
        led_blink_every = 500;
    if (receiver_disconnected)
        led_blink_every = 100;

    // blink led
    if (millis() - led_last_blink > led_blink_every) {
        led = !led;
        digitalWrite(13, led);
        led_last_blink = millis();
    }

    // run motors and servos 
    forward(ms1, ms2);
    claw_pull.write(pull);
    claw_grip.write(grip);

    // update 
    received_msg_cnt_last = received_msg_cnt_curr;

    // Debug Output
    Serial.print(received_msg_cnt_last);
    Serial.print(", ");
    Serial.print(ms1);
    Serial.print(", ");
    Serial.print(ms2);
    Serial.print(", ");
    Serial.print(pull);
    Serial.print(", ");
    Serial.println(grip);
}