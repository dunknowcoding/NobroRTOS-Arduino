// Requires both NobroRTOS and NobroRTOSCore.
#include <NobroRTOS.h>
#include <NobroRTOSCore.h>

static nobro::NobroApp<2, 1> app;
static nobro::core::Scheduler<1> scheduler;
static const uint32_t frequency = 10;
static uint32_t calls;
static bool admitted;

static void countCall(void*) { ++calls; }

void setup() {
  Serial.begin(115200);
  const uint32_t period = nobro::hz(frequency);
  app.task("counter", period);
  if (!app.admit()) {
    Serial.println(app.errorText());
    return;
  }
  static const nobro::core::Task tasks[] = {
    nobro::core::Task::periodic(1, 0, period, period, 200, countCall)
  };
  admitted = scheduler.begin(tasks, micros()) == nobro::core::ADMITTED;
  if (!admitted) Serial.println("Core admission failed");
}

void loop() {
  if (!admitted) return;
  scheduler.releaseDue(micros());
  scheduler.runReady();
  static uint32_t last;
  if (millis() - last >= 1000) {
    last = millis();
    Serial.println(calls);
  }
  yield();
}
