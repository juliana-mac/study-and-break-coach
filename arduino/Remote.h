#ifndef REMOTE_H
#define REMOTE_H

/** Commands the remote sends to the study timer. */
enum class RemoteCommand {
  None,
  Pause,
  Resume,
  Stop,
};

/** Start the IR receiver (IRremote library). Call once from setup(). */
void initializeRemote();

/**
 * Return the command for the button pressed since the last call, or None.
 * Play/Pause sends Resume when Node-RED reports a paused timer, otherwise Pause.
 * Func/Stop sends Stop.
 * A held button counts as one press because NEC repeat signals are ignored.
 */
RemoteCommand readRemoteCommand(bool timerPaused);

#endif
