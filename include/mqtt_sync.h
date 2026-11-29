#pragma once

#include <Arduino.h>

#if defined(ESP32)
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>

class MqttSync {
public:
  void configure(bool enabled, const char* host, uint16_t port, bool useTls,
                 const char* user, const char* pass, const char* prefix) {
    bool changed = (_enabled != enabled) ||
                   (_port != port) ||
                   (_useTls != useTls) ||
                   (strcmp(_host, host ? host : "") != 0) ||
                   (strcmp(_user, user ? user : "") != 0) ||
                   (strcmp(_pass, pass ? pass : "") != 0) ||
                   (strcmp(_prefix, (prefix && prefix[0]) ? prefix : "defro_k1p4") != 0);

    _enabled = enabled;
    strlcpy(_host, host ? host : "", sizeof(_host));
    _port = port ? port : (useTls ? 8883 : 1883);
    _useTls = useTls;
    strlcpy(_user, user ? user : "", sizeof(_user));
    strlcpy(_pass, pass ? pass : "", sizeof(_pass));
    strlcpy(_prefix, (prefix && prefix[0]) ? prefix : "defro_k1p4", sizeof(_prefix));

    if (changed) {
      if (_client.connected()) {
        _client.disconnect();
      }
      if (!_enabled || !_useTls) {
        delete _secureClient;
        _secureClient = nullptr;
      }
      _lastReconnectAttemptMs = 0;
    }

    _client.setBufferSize(_enabled ? 2048 : 128);
    _client.setSocketTimeout(3);
    _client.setKeepAlive(30);
    _client.setCallback([this](char* topic, byte* payload, unsigned int length) {
      this->onMessage(topic, payload, length);
    });
  }

  void loop(bool staConnected) {
    if (!_enabled || !_host[0] || !staConnected) {
      if (_client.connected()) {
        _client.disconnect();
      }
      return;
    }

    if (!_client.connected()) {
      unsigned long now = millis();
      if (_lastReconnectAttemptMs == 0 || (now - _lastReconnectAttemptMs >= 10000UL)) {
        _lastReconnectAttemptMs = now;
        reconnect();
      }
    } else {
      _client.loop();
    }
  }

  bool publishStatus(const String& json) {
    if (!_enabled || !_client.connected()) return false;
    String topic = String(_prefix) + "/status";
    bool ok = _client.publish(topic.c_str(), json.c_str(), true);
    if (ok) {
      _lastPublishMs = millis();
      _lastError = "";
    } else {
      _lastError = "Publish failed";
    }
    return ok;
  }

  bool hasPendingCommand() const { return _pendingCmd.length() > 0; }

  String takePendingCommand() {
    String cmd = _pendingCmd;
    _pendingCmd = "";
    return cmd;
  }

  bool isConnected() { return _enabled && _client.connected(); }
  const String& lastError() const { return _lastError; }
  unsigned long lastPublishMs() const { return _lastPublishMs; }

private:
  void reconnect() {
    if (_useTls) {
      if (!_secureClient) {
        _secureClient = new WiFiClientSecure();
      }
      _secureClient->setInsecure();
      _client.setClient(*_secureClient);
    } else {
      _client.setClient(_plainClient);
    }
    _client.setServer(_host, _port);

    String clientId = "defro-k1p4-" + String((uint32_t)ESP.getEfuseMac(), HEX);
    String availTopic = String(_prefix) + "/availability";

    bool ok = false;
    if (_user[0]) {
      ok = _client.connect(clientId.c_str(), _user, _pass, availTopic.c_str(), 0, true, "offline");
    } else {
      ok = _client.connect(clientId.c_str(), nullptr, nullptr, availTopic.c_str(), 0, true, "offline");
    }

    if (ok) {
      _lastError = "";
      _client.publish(availTopic.c_str(), "online", true);
      String cmdTopic = String(_prefix) + "/cmd";
      _client.subscribe(cmdTopic.c_str());
      Serial.printf("[MQTT] Połączono z %s:%u (%s)\n", _host, _port, _useTls ? "TLS" : "TCP");
    } else {
      _lastError = "rc=" + String(_client.state());
      Serial.printf("[MQTT] Błąd połączenia z %s:%u (%s)\n", _host, _port, _lastError.c_str());
    }
  }

  void onMessage(char* topic, byte* payload, unsigned int length) {
    if (!topic || !payload || length == 0 || length > 1024) return;
    String expectedTopic = String(_prefix) + "/cmd";
    if (strcmp(topic, expectedTopic.c_str()) != 0) return;

    _pendingCmd.reserve(length + 1);
    _pendingCmd = "";
    for (unsigned int i = 0; i < length; i++) {
      _pendingCmd += (char)payload[i];
    }
    _pendingCmd.trim();
    Serial.printf("[MQTT] Odebrano polecenie: %s\n", _pendingCmd.c_str());
  }

  bool _enabled = false;
  char _host[65] = "";
  uint16_t _port = 1883;
  bool _useTls = false;
  char _user[33] = "";
  char _pass[65] = "";
  char _prefix[33] = "defro_k1p4";

  WiFiClient _plainClient;
  WiFiClientSecure* _secureClient = nullptr;
  PubSubClient _client;

  unsigned long _lastReconnectAttemptMs = 0;
  unsigned long _lastPublishMs = 0;
  String _lastError = "";
  String _pendingCmd = "";
};

#else

class MqttSync {
public:
  void configure(bool, const char*, uint16_t, bool, const char*, const char*, const char*) {}
  void loop(bool) {}
  bool publishStatus(const String&) { return false; }
  bool hasPendingCommand() const { return false; }
  String takePendingCommand() { return ""; }
  bool isConnected() { return false; }
  String lastError() const { return ""; }
  unsigned long lastPublishMs() const { return 0; }
};

#endif
