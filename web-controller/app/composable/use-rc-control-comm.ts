import type { ControlCMD } from "~/types.ts";

export default function () {
  const state = ref<ControlCMD>({ steering: 0, throttle: 0 });

  // TODO: get url from app config
  const { send } = useWebSocket("ws://control.local/ws?token=1234", {
    onConnected(ws) {
      console.log("Connected!");
    },
    onDisconnected(ws, event) {
      console.log("Disconnected!", event.code);
    },
    onError(ws, event) {
      console.error("Error:", event);
    },
    onMessage(ws, event) {
      console.log("Message:", event.data);
    },
    immediate: true,
    autoConnect: true,
    autoReconnect: true
    //heartbeat: true,
  });

  watch(state, (value) => {
    send(JSON.stringify(value));
  });

  return {
    update: (cmd: Partial<ControlCMD>) => {
      state.value = { ...state.value, ...cmd };
    },
  };
}
