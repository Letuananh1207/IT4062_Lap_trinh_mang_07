import { BrowserRouter, Routes, Route, Navigate } from "react-router-dom";
import { AuthProvider, useAuth } from "./context/AuthContext.jsx";

import Login from "./pages/Login.jsx";
import Level from "./pages/Level.jsx";
import Home from "./pages/Home.jsx";
import Courses from "./pages/Courses.jsx";
import Lesson from "./pages/Lesson.jsx";
import Tests from "./pages/Tests.jsx";
import TestDetail from "./pages/TestDetail.jsx";
import Exercise from "./pages/Exercise.jsx";
import Chat from "./pages/Chat.jsx";
import TeacherGradeList from "./pages/TeacherGradeList.jsx";
import TeacherGrade from "./pages/TeacherGrade.jsx";
import DebugCommand from "./pages/DebugCommand.jsx";

function RequireAuth({ children }) {
  const { auth } = useAuth();
  if (!auth.userId) return <Navigate to="/login" replace />;
  return children;
}

export default function App() {
  return (
    <AuthProvider>
      <BrowserRouter>
        <Routes>
          <Route path="/login" element={<Login />} />

          <Route
            path="/level"
            element={
              <RequireAuth>
                <Level />
              </RequireAuth>
            }
          />

          <Route
            path="/"
            element={
              <RequireAuth>
                <Home />
              </RequireAuth>
            }
          >
            <Route index element={<Navigate to="courses" replace />} />
            <Route path="courses" element={<Courses />} />
            <Route path="lesson/:lessonId" element={<Lesson />} />

            <Route path="tests" element={<Tests />} />
            <Route path="test/:testId" element={<TestDetail />} />

            <Route path="exercise/:exerciseId" element={<Exercise />} />

            <Route path="chat" element={<Chat />} />

            <Route path="teacher/grade-list" element={<TeacherGradeList />} />
            <Route path="teacher/grade/:studentExId" element={<TeacherGrade />} />

            <Route path="debug" element={<DebugCommand />} />
          </Route>

          <Route path="*" element={<Navigate to="/" replace />} />
        </Routes>
      </BrowserRouter>
    </AuthProvider>
  );
}
