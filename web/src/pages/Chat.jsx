import { useEffect, useState } from "react";
import { sendCommand, safeField } from "../api/commandApi.js";

export default function Chat() {
  const [receiver, setReceiver] = useState("Client1");
  const [message, setMessage] = useState("");
  const [list, setList] = useState([]);
  const [msg, setMsg] = useState("");

  async function load() {
    try {
      setMsg("Loading...");
      const res = await sendCommand(`GET_CHAT|${safeField(receiver)}`);
      if (res.code >= 200 && res.code < 300) {
        setList(res.data?.messageList || []);
        setMsg("");
      } else setMsg(`${res.code} - ${res.message}`);
    } catch (e) {
      setMsg(e.message);
    }
  }

  async function send() {
    try {
      setMsg("Sending...");
      const safeMsg = safeField(message);
      const res = await sendCommand(`SEND_CHAT|${safeField(receiver)}|${safeMsg}`);
      setMsg(`${res.code} - ${res.message}`);
      setMessage("");
      await load();
    } catch (e) {
      setMsg(e.message);
    }
  }

  useEffect(() => { load(); }, []);

  return (
    <div style={{ marginTop: 12 }}>
      <h3>Trò chuyện</h3>

      <div className="row">
        <div style={{ flex: 1 }}>
          <label>Receiver name</label>
          <input value={receiver} onChange={(e)=>setReceiver(e.target.value)} />
        </div>
        <div style={{ display:"flex", alignItems:"end" }}>
          <button className="gray" onClick={load}>Refresh</button>
        </div>
      </div>

      <div className="item" style={{ marginTop: 12 }}>
        <div className="list">
          {list.map((m, i) => (
            <div key={i} className="item">
              <b>{m.sender}:</b> {m.message}
            </div>
          ))}
        </div>

        <div className="row" style={{ marginTop: 12 }}>
          <input value={message} onChange={(e)=>setMessage(e.target.value)} placeholder="Nhập tin nhắn..." />
          <button className="primary" onClick={send}>Send</button>
        </div>

        {msg && <div style={{ marginTop: 10 }}>{msg}</div>}
      </div>
    </div>
  );
}
