import { useEffect, useState } from "react";
import { useParams } from "react-router-dom";
import { sendCommand, safeField } from "../api/commandApi.js";

export default function Lesson() {
  const { lessonId } = useParams();
  const [data, setData] = useState(null);
  const [msg, setMsg] = useState("");

  useEffect(() => {
    (async () => {
      try {
        setMsg("Loading lesson...");
        const res = await sendCommand(`GET_LESSON|${safeField(lessonId)}`);
        if (res.code >= 200 && res.code < 300) {
          setData(res.data);
          setMsg("");
        } else setMsg(`${res.code} - ${res.message}`);
      } catch (e) {
        setMsg(e.message);
      }
    })();
  }, [lessonId]);

  return (
    <div style={{ marginTop: 12 }}>
      <h3>Màn hình bài học: {lessonId}</h3>
      {msg && <div>{msg}</div>}
      {data && (
        <div className="item">
          <div><b>Video:</b> <a href={data.video_link} target="_blank" rel="noreferrer">{data.video_link}</a></div>
          <div><b>Audio:</b> <a href={data.audio_link} target="_blank" rel="noreferrer">{data.audio_link}</a></div>

          <hr />

          <div><b>Passage:</b></div>
          <div className="mono">{data.passage}</div>

          <hr />

          <div><b>Words:</b> <a href={data.word_link} target="_blank" rel="noreferrer">{data.word_link}</a></div>
          <div><b>Grammar:</b> <a href={data.grammar_link} target="_blank" rel="noreferrer">{data.grammar_link}</a></div>
        </div>
      )}
    </div>
  );
}
