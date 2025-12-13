const net = require("net");
const express = require("express");
const cors = require("cors");

const TCP_HOST = "127.0.0.1";
const TCP_PORT = 5000;

const app = express();
app.use(cors());
app.use(express.json());

function sendTcpLine(command, timeoutMs = 5000) {
  return new Promise((resolve, reject) => {
    const sock = new net.Socket();
    let buf = "";

    const timer = setTimeout(() => {
      sock.destroy();
      reject(new Error("TCP timeout"));
    }, timeoutMs);

    sock.connect(TCP_PORT, TCP_HOST, () => {
      sock.write(command.trim() + "\n");
    });

    sock.on("data", (data) => {
      buf += data.toString("utf8");
      const idx = buf.indexOf("\n");
      if (idx >= 0) {
        const line = buf.slice(0, idx).trim();
        clearTimeout(timer);
        sock.end();
        resolve(line);
      }
    });

    sock.on("error", (e) => {
      clearTimeout(timer);
      reject(e);
    });
  });
}

app.post("/api/send", async (req, res) => {
  try {
    const { command } = req.body || {};
    if (!command || typeof command !== "string") {
      return res.status(400).json({ error: "Missing command" });
    }

    const line = await sendTcpLine(command);

    try {
      return res.json(JSON.parse(line));
    } catch {
      return res.json({ code: 0, message: "RAW", data: { raw: line } });
    }
  } catch (e) {
    res.status(500).json({ error: e.message });
  }
});

app.listen(3001, () => console.log("Bridge running: http://localhost:3001"));
