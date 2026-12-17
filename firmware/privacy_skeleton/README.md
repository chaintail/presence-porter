# Optional skeleton build blocked

The installed ESP32 2.0.17 XIAO build with PSRAM=opi found esp_camera.h but failed on tensorflow/lite/micro/micro_interpreter.h (missing TensorFlow Lite Micro). The installed ESP-DL model zoo has face models and no body pose model. The sibling browser's pose.task contains two float16 models totaling 5,777,468 bytes uncompressed, already larger than the default 3,342,336-byte application partition before adding code.

An int8 body-keypoint model and a compatible inference runtime are needed to test fit. No skeleton firmware or image output path was added. Without a linked build and tensor arena plan, flash and PSRAM use and a frame-rate estimate are unavailable.
