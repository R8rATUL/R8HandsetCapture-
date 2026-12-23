#pragma once

#include <Arduino.h>
#include <stdint.h>

class StateMachine {
 public:
  enum State : uint8_t {
    IDLE = 0,
    SCAN = 1,
    CAPTURE = 2,
    TRANSPORT = 3,
    ERROR = 4,
  };

  using TransitionCallback = void (*)(State from, State to, void* user);

  StateMachine();

  void begin(State initial = IDLE);
  bool transitionTo(State next);
  bool request(State next);

  State state() const;
  bool is(State candidate) const;

  static bool canTransition(State from, State to);
  static const char* stateName(State value);
  const char* stateName() const;

  void setCallback(TransitionCallback callback, void* user);

 private:
  State state_;
  TransitionCallback callback_;
  void* user_;
};
