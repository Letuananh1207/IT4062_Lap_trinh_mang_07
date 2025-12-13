import { useState } from "react";
import { useNavigate } from "react-router-dom";
import { sendCommand, safeField } from "../api/commandApi.js";
import { useAuth } from "../context/AuthContext.jsx";

export default function Login() {
  const nav = useNavigate();
  const { auth, setAuth } = useAuth();

  const [email, setEmail] = useState("a@gmail.com");
  const [username, setUsername] = useState(auth.username || "khanh");
  const [password, setPassword] = useState("123");
  const [role, setRole] = useState(auth.role || "student");
  const [msg, setMsg] = useState("");

  async function doLogin() {
    try {
      setMsg("Logging in...");
      const res = await sendCommand(`LOGIN|${safeField(email)}|${safeField(password)}`);
      if (res.code >= 200 && res.code < 300) {
        const userId = res.data?.userId || "";
        const uname = res.data?.username || username || "User";
        setAuth({ userId, username: uname, level: "A", role });
        nav("/level");
      } else setMsg(`${res.code} - ${res.message}`);
    } catch (e) {
      setMsg(e.message);
    }
  }

  async function doRegister() {
    try {
      setMsg("Registering...");
      const res = await sendCommand(
        `REGISTER|${safeField(email)}|${safeField(username)}|${safeField(password)}`
      );
      setMsg(`${res.code} - ${res.message}`);
    } catch (e) {
      setMsg(e.message);
    }
  }

  return (
    <div className="container">
      <div className="card">
        <h2>Đăng nhập</h2>

        <div className="row">
          <div style={{ flex: 1 }}>
            <label>Email</label>
            <input value={email} onChange={(e)=>setEmail(e.target.value)} />
          </div>
          <div style={{ flex: 1 }}>
            <label>Password</label>
            <input type="password" value={password} onChange={(e)=>setPassword(e.target.value)} />
          </div>
        </div>

        <div className="row" style={{ marginTop: 10 }}>
          <div style={{ flex: 1 }}>
            <label>Username (chỉ dùng cho Register)</label>
            <input value={username} onChange={(e)=>setUsername(e.target.value)} />
          </div>
          <div style={{ width: 220 }}>
            <label>Vai trò</label>
            <select value={role} onChange={(e)=>setRole(e.target.value)}>
              <option value="student">Học sinh</option>
              <option value="teacher">Giáo viên</option>
            </select>
          </div>
        </div>

        <div className="row" style={{ marginTop: 12 }}>
          <button className="primary" onClick={doLogin}>Login</button>
          <button className="gray" onClick={doRegister}>Register</button>
        </div>

        <div style={{ marginTop: 10 }}>{msg}</div>
        <div className="small" style={{ marginTop: 6 }}>
          Tip: Sau khi Register, bạn vẫn cần Login để lấy userId.
        </div>
      </div>
    </div>
  );
}
