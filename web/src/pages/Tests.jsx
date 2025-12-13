import { useEffect, useState } from "react";
import { useNavigate } from "react-router-dom";
import { sendCommand, safeField } from "../api/commandApi.js";
import { useAuth } from "../context/AuthContext.jsx";

export default function Tests() {
  const { auth } = useAuth();
  const nav = useNavigate();
  const [tests, setTests] = useState([]);
  const [msg, setMsg] = useState("");

  async function load() {
    try {
      setMsg("Loading tests...");
      const res = await sendCommand(`GET_TESTS|${safeField(auth.userId)}`);
      if (res.code >= 200 && res.code < 300) {
        setTests(res.data?.testList || []);
        setMsg("");
      } else setMsg(`${res.code} - ${res.message}`);
    } catch (e) {
      setMsg(e.message);
    }
  }

  useEffect(() => { load(); }, []);

  return (
    <div style={{ marginTop: 12 }}>
      <h3>Danh sách bài kiểm tra</h3>
      {msg && <div>{msg}</div>}
      <div className="list">
        {tests.map(t => (
          <div key={t.id} className="item" style={{ display:"flex", justifyContent:"space-between" }}>
            <div><b>{t.name}</b> — {t.id}</div>
            <button className="primary" onClick={()=>nav(`/test/${t.id}`)}>Làm bài</button>
          </div>
        ))}
      </div>
      <div className="row" style={{ marginTop: 12 }}>
        <button className="gray" onClick={load}>Reload</button>
      </div>
    </div>
  );
}
