/** @typedef {import('pear-interface')} */ /* global Pear */
const DHT = require("hyperdht");
const b4a = require("b4a");
const cenc = require("compact-encoding");

const controller = require("./binding");

const key = Pear.config.args[0];
if (!key) throw new Error("provide a key");

console.log("Connecting to:", key);
const publicKey = b4a.from(key, "hex");

const dht = new DHT();
const conn = dht.connect(publicKey);
conn.once("open", () => console.log("got connection!"));

conn.on("data", (data) => {
  const input = decodeInput(data);

  console.log("Received input:", input);

  if (input.x > -1 && input.y > -1) {
    if (input.mouseState === 1) {
      controller.mouseDown(input.x, input.y);
    } else if (input.mouseState === 2) {
      controller.mouseUp(input.x, input.y);
    } else {
      controller.mouseMove(input.x, input.y);
    }
  }

  if (input.key > -1) {
    controller.keyPress(input.key);
  }
});

function decodeInput(buffer) {
  const state = cenc.state();

  cenc.uint.preencode(state);
  cenc.float32.preencode(state);
  cenc.float32.preencode(state);

  state.buffer = buffer;
  const mouseState = cenc.uint.decode(state);
  const key = cenc.uint.decode(state);
  const x = cenc.float32.decode(state);
  const y = cenc.float32.decode(state);

  return {
    mouseState,
    key,
    x,
    y,
  };
}
