import React, { useState } from "react";
import { Link } from "react-router-dom";

function WordScrambleGame() {
  const [scrambledWord, setScrambledWord] = useState("olhel"); // Ví dụ: 'hello'
  const [userGuess, setUserGuess] = useState("");
  const [message, setMessage] = useState("");

  // Dữ liệu mẫu (chỉ dùng từ đầu tiên trong lần chơi này)
  const currentAnswer = "hello";

  const handleCheck = () => {
    if (userGuess.toLowerCase().trim() === currentAnswer) {
      setMessage("Chính xác! 🎉 Từ đúng là HELLO.");
      // Logic chuyển sang từ tiếp theo
    } else {
      setMessage("Sai rồi. Thử lại nhé!");
    }
  };

  return (
    <div className="min-h-screen bg-gradient-to-br from-yellow-50 to-orange-50 p-6">
      <div className="max-w-4xl mx-auto bg-white rounded-2xl shadow-xl p-8">
        <Link
          to="/games"
          className="inline-flex items-center text-blue-600 hover:text-blue-800 transition-colors mb-6"
        >
          <svg
            className="w-5 h-5 mr-1"
            fill="none"
            stroke="currentColor"
            viewBox="0 0 24 24"
          >
            <path
              strokeLinecap="round"
              strokeLinejoin="round"
              strokeWidth={2}
              d="M10 19l-7-7m0 0l7-7m-7 7h18"
            />
          </svg>
          Quay lại Trang trò chơi
        </Link>

        <h1 className="text-3xl font-bold text-gray-800 mb-2 flex items-center gap-2">
          🧩 Word Scramble
        </h1>
        <p className="text-gray-600 mb-6 border-b pb-4">
          Sắp xếp lại các chữ cái để tạo thành từ tiếng Anh có nghĩa. (Beginner)
        </p>

        {/* Khu vực trò chơi */}
        <div className="p-8 bg-yellow-100 rounded-xl border border-yellow-300 text-center shadow-inner">
          <h3 className="text-2xl font-semibold text-gray-800 mb-4">
            Từ lộn xộn của bạn:
          </h3>

          {/* Hiển thị từ lộn xộn */}
          <div className="text-6xl font-extrabold tracking-widest text-yellow-700 mb-8">
            {scrambledWord.toUpperCase()}
          </div>

          {/* Ô nhập liệu */}
          <input
            type="text"
            value={userGuess}
            onChange={(e) => setUserGuess(e.target.value)}
            placeholder="Nhập từ đúng vào đây..."
            className="w-full max-w-sm p-3 text-center text-xl border-2 border-yellow-400 rounded-lg focus:outline-none focus:ring-2 focus:ring-yellow-600 transition-all"
          />

          {/* Nút kiểm tra */}
          <button
            onClick={handleCheck}
            className="mt-6 px-8 py-3 bg-yellow-600 text-white font-semibold rounded-lg shadow-md hover:bg-yellow-700 transition-colors"
          >
            Kiểm tra
          </button>

          {/* Thông báo kết quả */}
          {message && (
            <p
              className={`mt-4 text-lg font-medium ${
                message.includes("Chính xác")
                  ? "text-green-600"
                  : "text-red-600"
              }`}
            >
              {message}
            </p>
          )}
        </div>

        <div className="mt-8 text-center">
          <button className="text-sm text-blue-600 hover:underline">
            Gợi ý (Sử dụng 1 điểm)
          </button>
        </div>
      </div>
    </div>
  );
}

export default WordScrambleGame;
