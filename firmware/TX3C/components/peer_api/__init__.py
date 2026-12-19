import esphome.codegen as cg
import esphome.config_validation as cv
from esphome import automation
from esphome.const import CONF_ID

DEPENDENCIES = ["wifi"]
AUTO_LOAD = ["network"]

peer_api_ns = cg.esphome_ns.namespace("tx3c_peer_api")
PeerApi = peer_api_ns.class_("PeerApi", cg.Component)
AllOffTrigger = peer_api_ns.class_("AllOffTrigger", automation.Trigger.template())

CONF_PORT = "port"
CONF_AUTHORIZATION = "authorization"
CONF_ON_ALL_OFF = "on_all_off"
CONF_TRIGGER_ID = "trigger_id"

CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(PeerApi),
        cv.Required(CONF_PORT): cv.port,
        cv.Required(CONF_AUTHORIZATION): cv.string,
        cv.Required(CONF_ON_ALL_OFF): automation.validate_automation(
            {cv.GenerateID(CONF_TRIGGER_ID): cv.declare_id(AllOffTrigger)}
        ),
    }
).extend(cv.COMPONENT_SCHEMA)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    cg.add(var.set_port(config[CONF_PORT]))
    cg.add(var.set_authorization(config[CONF_AUTHORIZATION]))
    for conf in config[CONF_ON_ALL_OFF]:
        trigger = cg.new_Pvariable(conf["trigger_id"], var)
        await automation.build_automation(trigger, [], conf)
