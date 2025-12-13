import { useState } from "react";
import { sendCommand } from "../api/commandApi.js";

export default function DebugCommand() {
  const [cmd, setCmd] = useState("REGISTER|a@gmail.com|khanh|123");
  const [out, setOut] = useState("");

  async function run() {
    try {
      setOut("...");
      const res = await sendCommand(cmd);
      setOut(JSON.stringify(res, null, 2));
    } catch (e) {
      setOut("ERROR: " + e.message);
    }
  }

  return (
    <div style={{ marginTop: 12 }}>
      <h3>Debug Command</h3>
      <div className="row">
        <input value={cmd} onChange={(e)=>setCmd(e.target.value)} />
        <button className="primary" onClick={run}>Send</button>
      </div>
      <pre className="mono item" style={{ marginTop: 12 }}>{out}</pre>
    </div>
  );
}
