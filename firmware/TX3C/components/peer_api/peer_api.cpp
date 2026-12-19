#include "peer_api.h"

namespace esphome {
namespace tx3c_peer_api {

AllOffTrigger::AllOffTrigger(PeerApi *parent) { parent->set_trigger(this); }

void PeerApi::loop() {
  WiFiClient client = server_.accept();
  if (!client)
    return;

  client.setTimeout(100);
  String request = client.readStringUntil('\n');
  request.trim();
  bool is_all_off = request == "POST /all_off HTTP/1.1" || request == "POST /all_off HTTP/1.0";
  bool authorized = false;

  while (client.connected()) {
    String header = client.readStringUntil('\n');
    header.trim();
    if (header.length() == 0)
      break;
    if (header.startsWith("Authorization:") || header.startsWith("authorization:")) {
      header = header.substring(header.indexOf(':') + 1);
      header.trim();
      authorized = header == authorization_.c_str();
    }
  }

  if (is_all_off && authorized) {
    client.print("HTTP/1.1 200 OK\r\nContent-Length: 0\r\nConnection: close\r\n\r\n");
    if (trigger_ != nullptr)
      trigger_->trigger();
  } else if (!authorized) {
    client.print("HTTP/1.1 401 Unauthorized\r\nWWW-Authenticate: Basic\r\nContent-Length: 0\r\nConnection: close\r\n\r\n");
  } else {
    client.print("HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\nConnection: close\r\n\r\n");
  }
  client.flush();
  client.stop();
}

}  // namespace tx3c_peer_api
}  // namespace esphome
