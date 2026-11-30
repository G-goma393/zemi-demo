#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include <M5Unified.h>
#include <M5StackChan.h>
#include <Avatar.h>

using namespace m5avatar;

Avatar avatar;

void printHelp() {
    Serial.println("\n=== StackChan #4 Servo & Avatar Test (0.1 deg unit) ===");
    Serial.println("  [0] Home position (goHome)");
    Serial.println("  [1] Yaw Left   (moveX: -450 -> -45.0 deg)");
    Serial.println("  [2] Yaw Right  (moveX: +450 -> +45.0 deg)");
    Serial.println("  [3] Pitch Up   (moveY:  600 ->  60.0 deg)");
    Serial.println("  [4] Pitch Down (moveY:  150 ->  15.0 deg)");
    Serial.println("  [5] Normalized LookAt Demo");
    Serial.println("  [i] Print Current Angles");
    Serial.println("  [h/a/s/n] Expression: Happy / Angry / Sad / Neutral");
    Serial.println("=======================================================\n");
}

void setup() {
    auto cfg = M5.config();
    cfg.serial_baudrate = 115200;
    M5.begin(cfg);

    Serial.begin(115200);
    unsigned long start = millis();
    while (!Serial && (millis() - start < 2000)) {
        delay(10);
    }
    Serial.println("StackChan #4 Booting...");

    M5StackChan.begin();
    M5StackChan.setServoPowerEnabled(true);
    delay(200);

    M5StackChan.Motion.goHome(500);

    avatar.init();
    avatar.setExpression(Expression::Neutral);

    printHelp();
}

void loop() {
    M5.update();
    M5StackChan.update();

    if (Serial.available() > 0) {
        char cmd = Serial.read();
        switch (cmd) {
            case '0':
                Serial.println("CMD: goHome");
                M5StackChan.Motion.goHome(500);
                break;

            case '1':
                Serial.println("CMD: Yaw -45.0 deg (-450)");
                M5StackChan.Motion.moveX(-450, 500);
                break;

            case '2':
                Serial.println("CMD: Yaw +45.0 deg (+450)");
                M5StackChan.Motion.moveX(450, 500);
                break;

            case '3':
                // Y軸(Pitch)は 50〜850 (5.0〜85.0度) の範囲内で制御
                Serial.println("CMD: Pitch 60.0 deg (600)");
                M5StackChan.Motion.moveY(600, 500);
                break;

            case '4':
                Serial.println("CMD: Pitch 15.0 deg (150)");
                M5StackChan.Motion.moveY(150, 500);
                break;

            case '5':
                Serial.println("CMD: lookAtNormalized sequence");
                M5StackChan.Motion.lookAtNormalized(-0.5f, 0.0f, 500);
                delay(800);
                M5StackChan.Motion.lookAtNormalized(0.5f, 0.0f, 500);
                delay(800);
                M5StackChan.Motion.lookAtNormalized(0.0f, 0.5f, 500);
                delay(800);
                M5StackChan.Motion.goHome(500);
                break;

            case 'i': {
                int x = M5StackChan.Motion.getCurrentXAngle();
                int y = M5StackChan.Motion.getCurrentYAngle();
                Serial.printf("Current Angle -> X: %d (%.1f deg), Y: %d (%.1f deg)\n", x, x / 10.0f, y, y / 10.0f);
                break;
            }

            case 'n': avatar.setExpression(Expression::Neutral); break;
            case 'h': avatar.setExpression(Expression::Happy); break;
            case 'a': avatar.setExpression(Expression::Angry); break;
            case 's': avatar.setExpression(Expression::Sad); break;
            case '?': printHelp(); break;
            default: break;
        }
    }

    delay(10);
}
