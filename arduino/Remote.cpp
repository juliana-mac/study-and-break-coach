#include "Remote.h"

#include <Arduino.h>

// The Elegoo remote uses the NEC protocol. Decoding only NEC keeps the sketch smaller.
#define DECODE_NEC
// Keep IRremote from configuring the Uno's built-in LED pin (D13), used for ECHO.
#define NO_LED_FEEDBACK_CODE
#include <IRremote.hpp>

namespace {
constexpr uint8_t IR_RECEIVER_PIN = 11;

// IRremote decodes NEC LSB-first, so reverse the command byte in Elegoo's MSB-first codes.
constexpr uint16_t PLAY_PAUSE_COMMAND = 0x40; // 0xFF02FD: reverse 0x02.
constexpr uint16_t FUNC_STOP_COMMAND = 0x47; // 0xFFE21D: reverse 0xE2.
constexpr uint16_t ELEGOO_REMOTE_ADDRESS = 0x00;
}

void initializeRemote() {
  IrReceiver.begin(IR_RECEIVER_PIN);
}

RemoteCommand readRemoteCommand(bool timerPaused) {
  if (!IrReceiver.decode()) {
    return RemoteCommand::None;
  }

  const IRData received = IrReceiver.decodedIRData;
  IrReceiver.resume(); // Start listening for the next press.

  // A held button sends repeat signals; count it as one press.
  if (received.flags & IRDATA_FLAGS_IS_REPEAT) {
    return RemoteCommand::None;
  }

  if ((received.protocol != NEC && received.protocol != NEC2) ||
      received.address != ELEGOO_REMOTE_ADDRESS) {
    return RemoteCommand::None;
  }

  switch (received.command) {
    case PLAY_PAUSE_COMMAND:
      return timerPaused ? RemoteCommand::Resume : RemoteCommand::Pause;
    case FUNC_STOP_COMMAND:
      return RemoteCommand::Stop;
    default:
      return RemoteCommand::None;
  }
}
