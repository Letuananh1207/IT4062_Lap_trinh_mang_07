import { useEffect, useState } from "react";
import { useNavigate } from "react-router-dom";
import { sendCommand, safeField } from "../api/commandApi.js";
import { useAuth } from "../context/AuthContext.jsx";

export default function Courses() {
  const { auth } = useAuth();
  const nav = useNavigate();
  const [lessons, setLessons] = useState([]);
  const [msg, setMsg] = useState("");

  async function load() {
    try {
      setMsg("Loading lessons...");
      const res = await sendCommand(`GET_LESSONS|${safeField(auth.userId)}`);
      if (res.code >= 200 && res.code < 300) {
        setLessons(res.data?.lessonList || []);
        setMsg("");
      } else setMsg(`${res.code} - ${res.message}`);
    } catch (e) {
      setMsg(e.message);
    }
  }

  useEffect(() => { load(); }, []);

  return (
    <div style={{ marginTop: 12 }}>
      <h3>Danh sách khóa học</h3>
      {msg && <div>{msg}</div>}
      <div className="list">
        {lessons.map((l) => (
          <div className="item" key={l.id} style={{ display:"flex", justifyContent:"space-between", gap: 10 }}>
            <div>
              <b>{l.name}</b>
              <div className="small">
                LessonId: {l.id} — Exercises: {(l.exerciseList || []).join(", ")}
              </div>
            </div>
            <div className="row">
              <button className="primary" onClick={()=>nav(`/lesson/${l.id}`)}>Mở bài</button>
              {(l.exerciseList || []).length > 0 && (
                <button className="gray" onClick={()=>nav(`/exercise/${l.exerciseList[0]}`)}>Bài tập</button>
              )}
            </div>
          </div>
        ))}
      </div>

      <div className="row" style={{ marginTop: 12 }}>
        <button className="gray" onClick={load}>Reload</button>
      </div>
    </div>
  );
}
