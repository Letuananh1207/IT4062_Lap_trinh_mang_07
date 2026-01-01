import { Routes, Route, Navigate } from "react-router-dom";
import Login from "./pages/Login";
import Home from "./pages/Home";
import Dashboard from "./pages/Dashboard";
import Chat from "./pages/Chat";
import Games from "./pages/Games";
// 🎉 Import các component game chi tiết
import VocabularyMatchGame from "./pages/games/VocabularyMatchGame";
import GrammarRaceGame from "./pages/games/GrammarRaceGame";
import WordScrambleGame from "./pages/games/WordScrambleGame";
import IdiomQuizGame from "./pages/games/IdiomQuizGame";

function App() {
  return (
    <Routes>
      {/* Login không có navbar */}
      <Route path="/login" element={<Login />} />

      {/* Layout Home (Bao gồm Navbar) */}
      <Route path="/" element={<Home />}>
        {/* Route chính */}
        <Route index element={<Dashboard />} />
        <Route path="chat" element={<Chat />} />

        {/* Route Games (Trang tổng quan các trò chơi) */}
        <Route path="games" element={<Games />} />

        {/* 🎉 Route chi tiết cho từng trò chơi */}
        <Route path="games/match" element={<VocabularyMatchGame />} />
        <Route path="games/grammar-race" element={<GrammarRaceGame />} />
        <Route path="games/scramble" element={<WordScrambleGame />} />
        <Route path="games/idiom-quiz" element={<IdiomQuizGame />} />
      </Route>

      {/* fallback */}
      <Route path="*" element={<Navigate to="/" />} />
    </Routes>
  );
}

export default App;
