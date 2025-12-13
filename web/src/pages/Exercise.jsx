import { useEffect, useState } from "react";
import { useParams } from "react-router-dom";
import { sendCommand, safeField } from "../api/commandApi.js";

export default function Exercise() {
  const { exerciseId } = useParams();
  const [question, setQuestion] = useState("");
  const [text, setText] = useState("");
  const [msg, setMsg] = useState("");
  const [score, setScore] = useState(null);

  useEffect(() => {
    (async () => {
      try {
        setMsg("Loading exercise...");
        const res = await sendCommand(`GET_EXERCISE|${safeField(exerciseId)}`);
        if (res.code >= 200 && res.code < 300) {
          setQuestion(res.data?.question || "");
          setMsg("");
        } else setMsg(`${res.code} - ${res.message}`);
      } catch (e) {
        setMsg(e.message);
      }
    })();
  }, [exerciseId]);

  async function submit() {
    try {
      setMsg("Submitting...");
      const safeText = safeField(text); // tránh '|'
      const res = await sendCommand(`SUBMIT_EXERCISE|${safeField(exerciseId)}|${safeText}`);
      setMsg(`${res.code} - ${res.message}`);
    } catch (e) {
      setMsg(e.message);
    }
  }

  async function loadScore() {
    try {
      setMsg("Loading score...");
      const res = await sendCommand(`GET_EXERCISE_SCORE|${safeField(exerciseId)}`);
      if (res.code >= 200 && res.code < 300) {
        setScore(res.data);
        setMsg("");
      } else setMsg(`${res.code} - ${res.message}`);
    } catch (e) {
      setMsg(e.message);
    }
  }

  return (
    <div style={{ marginTop: 12 }}>
      <h3>Bài tập: {exerciseId}</h3>

      <div className="item">
        <b>Đề:</b>
        <div className="mono" style={{ marginTop: 6 }}>{question}</div>

        <div style={{ marginTop: 10 }}>
          <b>Bài làm (TEXT):</b>
          <textarea rows={6} value={text} onChange={(e)=>setText(e.target.value)} />
          <div className="small">Không dùng ký tự <b>|</b> trong bài làm (vì command dùng dấu |).</div>
        </div>

        <div className="row" style={{ marginTop: 12 }}>
          <button className="primary" onClick={submit}>Submit</button>
          <button className="gray" onClick={loadScore}>Xem điểm</button>
        </div>

        {msg && <div style={{ marginTop: 10 }}>{msg}</div>}

        {score && (
          <div style={{ marginTop: 10 }}>
            <div><b>Score:</b> {score.score}</div>
            <div><b>Comment:</b> {score.comment}</div>
          </div>
        )}
      </div>
    </div>
  );
}
