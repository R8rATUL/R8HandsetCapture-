#include "state_machine.h"

StateMachine::StateMachine() : state_(IDLE), callback_(nullptr), user_(nullptr) {}

void StateMachine::begin(State initial) { state_ = initial; }

bool StateMachine::canTransition(State from, State to) {
  if (from == to) {
    return true;
  }
  switch (from) {
    case IDLE:
      return to == SCAN || to == ERROR;
    case SCAN:
      return to == IDLE || to == CAPTURE || to == ERROR;
    case CAPTURE:
      return to == SCAN || to == TRANSPORT || to == ERROR;
    case TRANSPORT:
      return to == IDLE || to == SCAN || to == ERROR;
    case ERROR:
      return to == IDLE;
  }
  return false;
}

bool StateMachine::transitionTo(State next) {
  if (next == state_) {
    return true;
  }
  if (!canTransition(state_, next)) {
    return false;
  }
  const State previous = state_;
  state_ = next;
  if (callback_ != nullptr) {
    callback_(previous, next, user_);
  }
  return true;
}

bool StateMachine::request(State next) { return transitionTo(next); }

StateMachine::State StateMachine::state() const { return state_; }

bool StateMachine::is(State candidate) const { return state_ == candidate; }

const char* StateMachine::stateName(State value) {
  switch (value) {
    case IDLE:
      return "IDLE";
    case SCAN:
      return "SCAN";
    case CAPTURE:
      return "CAPTURE";
    case TRANSPORT:
      return "TRANSPORT";
    case ERROR:
      return "ERROR";
  }
  return "UNKNOWN";
}

const char* StateMachine::stateName() const { return stateName(state_); }

void StateMachine::setCallback(TransitionCallback callback, void* user) {
  callback_ = callback;
  user_ = user;
}
