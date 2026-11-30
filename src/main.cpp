#include <Arduino.h>
#include <M5Unified.h>
#include <StackChanBSP.h>
#include <Avatar.h>

using namespace m5avatar;

StackChanBSP bsp;
Avatar avatar;

void setup() {
    // 1. M5Unified (CoreS3本体) の初期化
    auto cfg = M5.config();
    cfg.serial_baudrate = 115200;
    M5.begin(cfg);

    Serial.begin(115200);
    // USB CDC接続待ち（タイムアウト付き）
    unsigned long start = millis();
    while (!Serial && (millis() - start < 2000)) {
        delay(10);
    }
    Serial.println("StackChan #4 Booting...");

    // 2. StackChanベース基板（サーボ、IOエキスパンダ、I2C等）の初期化
    bsp.begin();

    // 初期姿勢へ移動（X軸: 0度, Y軸: 0度）
    // ※Y軸はハードウェア保護のため 5〜85度の範囲内で制御すること
    bsp.setServoAngle(0, 0);
    bsp.setServoAngle(1, 15);

    // 3. アバター描画タスクの開始（別FreeRTOSタスクで自動描画・まばたき）
    avatar.init();
    avatar.setExpression(Expression::Neutral);

    Serial.println("Setup Complete.");
}

void loop() {
    M5.update();

    // 動作確認用：画面タッチで表情を切り替え
    if (M5.Touch.getCount() > 0) {
        auto t = M5.Touch.getDetail();
        if (t.wasPressed()) {
            avatar.setExpression(Expression::Happy);
            Serial.println("Touch detected -> Expression: Happy");
        }
    }

    // 動作確認用：USBシリアルからのテストコマンド受信
    if (Serial.available() > 0) {
        char cmd = Serial.read();
        if (cmd == 'n') avatar.setExpression(Expression::Neutral);
        if (cmd == 'h') avatar.setExpression(Expression::Happy);
        if (cmd == 'a') avatar.setExpression(Expression::Angry);
        if (cmd == 's') avatar.setExpression(Expression::Sad);
    }

    delay(10);
}
