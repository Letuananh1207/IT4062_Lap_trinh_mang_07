import { useEffect, useMemo, useState } from "react";
import { useParams } from "react-router-dom";
import { sendCommand, safeField } from "../api/commandApi.js";

export default function TestDetail() {
  const { testId } = useParams();
  const [qs, setQs] = useState([]);
  const [idx, setIdx] = useState(0);
  const [ans, setAns] = useState({});
  const [msg, setMsg] = useState("");

  useEffect(() => {
    (async () => {
      try {
        setMsg("Loading test...");
        const res = await sendCommand(`GET_TEST|${safeField(testId)}`);
        if (res.code >= 200 && res.code < 300) {
          setQs(res.data?.questionList || []);
          setIdx(0);
          setAns({});
          setMsg("");
        } else setMsg(`${res.code} - ${res.message}`);
      } catch (e) {
        setMsg(e.message);
      }
    })();
  }, [testId]);

  const current = qs[idx];

  const score = useMemo(() => {
    // demo chấm client: server có field "corectAns" (typo)
    let s = 0;
    qs.forEach((q, i) => {
      const correct = q.corectAns;
      if (ans[i] && correct && ans[i] === correct) s++;
    });
    return s;
  }, [qs, ans]);

  function choose(option) {
    setAns(prev => ({ ...prev, [idx]: option }));
  }

  return (
    <div style={{ marginTop: 12 }}>
      <h3>Bài kiểm tra: {testId}</h3>
      {msg && <div>{msg}</div>}

      {current && (
        <div className="item">
          <div><b>Câu {idx + 1}/{qs.length}:</b> {current.question}</div>

          <div style={{ marginTop: 10 }} className="list">
            {(current.answerList || []).map((opt) => (
              <label key={opt} className="item" style={{ cursor:"pointer" }}>
                <input
                  type="radio"
                  name="opt"
                  checked={ans[idx] === opt}
                  onChange={() => choose(opt)}
                  style={{ width: "auto", marginRight: 8 }}
                />
                {opt}
              </label>
            ))}
          </div>

          <div className="row" style={{ marginTop: 12 }}>
            <button className="gray" disabled={idx === 0} onClick={() => setIdx(i => i - 1)}>Prev</button>
            <button className="gray" disabled={idx === qs.length - 1} onClick={() => setIdx(i => i + 1)}>Next</button>
            <button className="primary" onClick={() => alert(`Điểm demo: ${score}/${qs.length}`)}>
              Submit (demo)
            </button>
          </div>

          <div className="small" style={{ marginTop: 8 }}>
            Lưu ý: server chưa có SUBMIT_TEST nên đây là chấm điểm demo ở client.
          </div>
        </div>
      )}
    </div>
  );
}
