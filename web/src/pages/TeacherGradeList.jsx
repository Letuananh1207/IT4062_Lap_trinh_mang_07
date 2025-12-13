import { useState } from "react";
import { useNavigate } from "react-router-dom";
import { sendCommand, safeField } from "../api/commandApi.js";
import { useAuth } from "../context/AuthContext.jsx";

export default function TeacherGradeList() {
  const { auth } = useAuth();
  const nav = useNavigate();

  const [exerciseId, setExerciseId] = useState("E1");
  const [list, setList] = useState([]);
  const [msg, setMsg] = useState("");

  async function load() {
    try {
      setMsg("Loading...");
      const res = await sendCommand(`GET_STUDENT_EXERCISE|${safeField(exerciseId)}`);
      if (res.code >= 200 && res.code < 300) {
        setList(res.data?.studentexList || []);
        setMsg("");
      } else setMsg(`${res.code} - ${res.message}`);
    } catch (e) {
      setMsg(e.message);
    }
  }

  if (auth.role !== "teacher") {
    return <div style={{ marginTop: 12 }} className="item">Bạn không phải giáo viên.</div>;
  }

  return (
    <div style={{ marginTop: 12 }}>
      <h3>Danh sách chấm điểm</h3>

      <div className="row">
        <div style={{ flex: 1 }}>
          <label>Exercise ID</label>
          <input value={exerciseId} onChange={(e)=>setExerciseId(e.target.value)} />
        </div>
        <div style={{ display:"flex", alignItems:"end" }}>
          <button className="gray" onClick={load}>Load</button>
        </div>
      </div>

      {msg && <div style={{ marginTop: 10 }}>{msg}</div>}

      <div className="list" style={{ marginTop: 12 }}>
        {list.map((id) => (
          <div key={id} className="item" style={{ display:"flex", justifyContent:"space-between" }}>
            <div><b>{id}</b></div>
            <button className="primary" onClick={() => nav(`/teacher/grade/${id}`)}>Chấm</button>
          </div>
        ))}
      </div>
    </div>
  );
}
