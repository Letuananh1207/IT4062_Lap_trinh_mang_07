import { NavLink, Outlet, useNavigate } from "react-router-dom";
import { useAuth } from "../context/AuthContext.jsx";

export default function Home() {
  const { auth, logout } = useAuth();
  const nav = useNavigate();

  return (
    <div className="container">
      <div className="card">
        <div style={{ display:"flex", justifyContent:"space-between", gap: 10, flexWrap:"wrap" }}>
          <div>
            <b>{auth.username}</b> — Level: <b>{auth.level || "?"}</b> — Role: <b>{auth.role}</b>
          </div>
          <div className="row">
            <button className="gray" onClick={() => { logout(); nav("/login"); }}>Logout</button>
          </div>
        </div>

        <div className="nav" style={{ marginTop: 12 }}>
          <NavLink to="courses" className={({isActive})=> isActive ? "active" : ""}>Khóa học</NavLink>
          <NavLink to="tests" className={({isActive})=> isActive ? "active" : ""}>Test</NavLink>
          <NavLink to="chat" className={({isActive})=> isActive ? "active" : ""}>Trò chuyện</NavLink>
          <NavLink to="debug" className={({isActive})=> isActive ? "active" : ""}>Debug</NavLink>
          {auth.role === "teacher" && (
            <NavLink to="teacher/grade-list" className={({isActive})=> isActive ? "active" : ""}>Chấm điểm</NavLink>
          )}
        </div>

        <Outlet />
      </div>
    </div>
  );
}
