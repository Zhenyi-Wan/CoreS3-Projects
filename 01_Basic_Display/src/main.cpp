#include <LittleFS.h>
#include <M5Unified.h>

// Create an image canvas
M5Canvas roomCanvas(&M5.Display);

// Room position
float currentX = 0.0f;
float targetX = 0.0f;
float currentY = 0.0f;
float targetY = 0.0f;

// Movement settings
const float MOVE_RANGE = 10.0f;
const float SENSITIVITY_X = 50.0f;
const float SENSITIVITY_Y = 20.0f;
const float SMOOTHING = 0.15f;
const float DEAD_ZONE = 0.04f;

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);
    Serial.begin(115200);

    M5.Display.setRotation(0);
    M5.Display.fillScreen(TFT_BLACK);

    // Initialize the filesystem
    if (!LittleFS.begin(true)) {
        M5.Display.setTextColor(TFT_RED);
        M5.Display.setCursor(10, 10);
        M5.Display.println("Filesystem Error");
        return;
    }

    // Create an image canvas
    roomCanvas.setColorDepth(16);

    if (roomCanvas.createSprite(320, 240) == nullptr) {
        M5.Display.println("Canvas Error");
        return;
    }

    // Decode the JPEG image into memory
    roomCanvas.fillSprite(TFT_BLACK);
    roomCanvas.drawJpgFile(LittleFS, "/room.jpg", 0, 0);

    // Display the initial image
    roomCanvas.pushSprite(0, 0);
}

void loop() {
    M5.update();
    M5.Imu.update();

    // Read accelerometer data
    auto imuData = M5.Imu.getImuData();
    float accelX = imuData.accel.x;
    float accelY = imuData.accel.y;

    // Apply dead zone
    if (fabsf(accelX) < DEAD_ZONE) {
        accelX = 0.0f;
    }

    if (fabsf(accelY) < DEAD_ZONE) {
        accelY = 0.0f;
    }

    // Calculate target position
    targetX = accelX * SENSITIVITY_X;
    targetY = accelY * SENSITIVITY_Y;

    // Limit movement range
    targetX = constrain(targetX, -MOVE_RANGE, MOVE_RANGE);
    targetY = constrain(targetY, -MOVE_RANGE, MOVE_RANGE);

    // Smooth movement
    currentX += (targetX - currentX) * SMOOTHING;
    currentY += (targetY - currentY) * SMOOTHING;

    // Check whether the position has changed
    int newX = (int)currentX;
    int newY = (int)currentY;

    static int lastX = 999;
    static int lastY = 999;

    if (newX != lastX || newY != lastY) {
        roomCanvas.pushSprite(newX, newY);

        lastX = newX;
        lastY = newY;
    }

    delay(20);
}