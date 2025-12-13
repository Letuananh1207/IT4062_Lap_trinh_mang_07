import { useState } from "react";
import { useParams } from "react-router-dom";
import { sendCommand, safeField } from "../api/commandApi.js";
import { useAuth } from "../context/AuthContext.jsx";

export default function TeacherGrade() {
  const { auth } = useAuth();
  const { studentExId } = useParams();
  const [score, setScore] = useState("9.5");
  const [comment, setComment] = useState("Good job");
  const [msg, setMsg] = useState("");

  async function submit() {
    try {
      setMsg("Submitting...");
      const res = await sendCommand(
        `SUBMIT_STUDENT_EXERCISE|${safeField(studentExId)}|${safeField(score)}|${safeField(comment)}`
      );
      setMsg(`${res.code} - ${res.message}`);
    } catch (e) {
      setMsg(e.message);
    }
  }

  if (auth.role !== "teacher") {
    return <div style={{ marginTop: 12 }} className="item">Bạn không phải giáo viên.</div>;
  }

  return (
    <div style={{ marginTop: 12 }}>
      <h3>Chấm điểm: {studentExId}</h3>

      <div className="item">
        <div className="row">
          <div style={{ flex: 1 }}>
            <label>Điểm</label>
            <input value={score} onChange={(e)=>setScore(e.target.value)} />
          </div>
          <div style={{ flex: 2 }}>
            <label>Comment</label>
            <input value={comment} onChange={(e)=>setComment(e.target.value)} />
            <div className="small">Không dùng ký tự <b>|</b> trong comment.</div>
          </div>
        </div>

        <div className="row" style={{ marginTop: 12 }}>
          <button className="primary" onClick={submit}>Submit</button>
        </div>

        {msg && <div style={{ marginTop: 10 }}>{msg}</div>}
      </div>
    </div>
  );
}
