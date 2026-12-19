# TX3C

Firmware for the Sonoff TX3C 3-gang touch switch, and the T0/T1/T3 3-gang boards that use the same pins. The module is an ESP8285 with 1 MB of flash. Product string on the eWeLink device is `TX3C`, uiid 8.

Built with ESPHome 2026.10.1. `min_version` is 2026.1.0. Peer control uses a compact authenticated HTTP endpoint on port 6054 to fit the TX3C's 1 MB flash and retain OTA headroom.

## What it runs

Each gang is a local switch. The touch pad toggles that relay on the switch itself. Home Assistant is not required for the press to change the gang.
The ESPHome native API exposes a `restart` action for remotely rebooting the node. Each gang press runs an ordered action list (`script`); see `example.yaml` and the household configuration section below.

| Function | GPIO |
| --- | --- |
| Button 1 | GPIO0, pull-up, inverted |
| Button 2 | GPIO9, pull-up, inverted |
| Button 3 | GPIO10, pull-up, inverted |
| Relay 1 | GPIO12 |
| Relay 2 | GPIO5 |
| Relay 3 | GPIO4 |
| Link LED | GPIO13, active low |

GPIO9 and GPIO10 are safe here because the flash is inside the ESP8285. Do not use this map on an ESP8266 module that stores its firmware in an external flash chip.

The logger UART is off (`baud_rate: 0`) so logging does not disturb the serial pins. The API reboot timer is `0s`. A switch with no native API client would otherwise restart every 15 minutes. The Wi-Fi reboot timer stays at its default.

`restore_from_flash` keeps the gang state across later reboots. The first boot has nothing saved, so each `gangN_restore` value is what that relay does once. Set `RESTORE_DEFAULT_ON` for a gang that is already on, or the first boot turns it off.

## First install is serial

Stock eWeLink, including firmware 3.4.1, does not accept an ESPHome upload. `esphome upload` to the eWeLink address is not a flash.

Disconnect the switch from mains before opening it. Power the board from a 3.3 V serial adapter only. Hold GPIO0 to ground while the board powers up. On the T0 US 3-gang, that pad is R19 on hardware v1 and R18 on v2.0.1. The boot log baud is 74880. Write `firmware.ota.bin` from the serial tool. After this image is running, later updates use OTA on port 8266.

```sh
esphome compile example.yaml
```

The file is `.esphome/build/<node name>/.pioenvs/<node name>/firmware.bin` for the serial write. Do not write a bootloader image from another chip.

```sh
esphome upload example.yaml --device <lamp-address> \
  --file .esphome/build/<node name>/.pioenvs/<node name>/firmware.bin \
  --ota-platform esphome
```

Use that upload only after the serial install. ESPHome reads `ota_password` from `secrets.yaml`.

## Configuration

```sh
cp secrets.yaml.example secrets.yaml
```

| Secret | Used for |
| --- | --- |
| `wifi_network`, `wifi_password` | The switch joins this network. `fast_connect` skips the scan. |
| `fallback_wifi_password` | The fallback AP. At least 8 characters. |
| `ota_password` | Later ESPHome uploads. |

Copy `example.yaml` and set `node_name` plus the three gang names.

## Button action arrays

Define scripts named `gang_1_actions`, `gang_2_actions`, and `gang_3_actions` in each device yaml. Each script's `then` list is its ordered action array and can contain as many ESPHome actions as needed. Put light and peer addresses in named ESPHome substitutions, then use those substitutions in the action URLs. For example, a switch can call a light directly with `http_request.post`:

```yaml
- http_request.post:
    url: http://${BedroomLightIP}/light/Bedroom%20ceiling/turn_off
    request_headers:
      Authorization: !secret local_control_authorization
```

Every controlled lamp needs `web_server` enabled with authentication. The TX3C package exposes an authenticated `POST /all_off` endpoint on port 6054. It runs `peer_all_off_local`, which must contain only local light actions; it does not contact another peer. The caller's all-off script can therefore contact the peer and then run its own light actions without loops.

Lamp REST control uses port 80. Set `local_control_authorization` to `Basic ` followed by base64 of the lamp's `username:password`. Both lamp and peer requests use unencrypted HTTP, so keep them on a trusted home LAN and do not expose these endpoints to the internet. The native ESPHome API configuration remains separate.
