#pragma once

#include <ESP8266WiFi.h>

#include "esphome/core/automation.h"
#include "esphome/core/component.h"

namespace esphome {
namespace tx3c_peer_api {

class PeerApi;

class AllOffTrigger : public Trigger<> {
 public:
  explicit AllOffTrigger(PeerApi *parent);
};

class PeerApi : public Component {
 public:
  void set_port(uint16_t port) { port_ = port; }
  void set_authorization(const std::string &authorization) { authorization_ = authorization.c_str(); }
  void set_trigger(Trigger<> *trigger) { trigger_ = trigger; }

  void setup() override { server_.begin(port_); }
  void loop() override;

 protected:
  uint16_t port_{6054};
  std::string authorization_;
  WiFiServer server_{6054};
  Trigger<> *trigger_{nullptr};
};

}  // namespace tx3c_peer_api
}  // namespace esphome
