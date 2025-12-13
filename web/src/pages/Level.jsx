import { useState } from "react";
import { useNavigate } from "react-router-dom";
import { sendCommand, safeField } from "../api/commandApi.js";
import { useAuth } from "../context/AuthContext.jsx";

export default function Level() {
  const { auth, setAuth } = useAuth();
  const nav = useNavigate();
  const [level, setLevel] = useState(auth.level || "A");
  const [msg, setMsg] = useState("");

  async function save() {
    try {
      setMsg("Saving...");
      const res = await sendCommand(`SELECT_LEVEL|${safeField(auth.userId)}|${safeField(level)}`);
      if (res.code >= 200 && res.code < 300) {
        setAuth({ ...auth, level });
        nav("/");
      } else setMsg(`${res.code} - ${res.message}`);
    } catch (e) {
      setMsg(e.message);
    }
  }

  return (
    <div className="container">
      <div className="card">
        <h2>Chọn cấp độ</h2>

        <select value={level} onChange={(e)=>setLevel(e.target.value)}>
          <option value="A">A (Basic)</option>
          <option value="B">B (Intermediate)</option>
          <option value="C">C (Advanced)</option>
        </select>

        <div className="row" style={{ marginTop: 12 }}>
          <button className="primary" onClick={save}>Xác nhận</button>
        </div>

        <div style={{ marginTop: 10 }}>{msg}</div>
      </div>
    </div>
  );
}
