import React from "react";
import { Link } from "react-router-dom";

function VocabularyMatchGame() {
  // Dữ liệu mẫu cho trò chơi ghép từ
  const matches = [
    { id: 1, word: "Diligent", definition: "Chăm chỉ, siêng năng" },
    { id: 2, word: "Eccentric", definition: "Lập dị, kỳ quặc" },
    { id: 3, word: "Fluctuate", definition: "Dao động, lên xuống" },
    { id: 4, word: "Versatile", definition: "Đa năng, linh hoạt" },
  ];

  // Tạo danh sách các thẻ có thể kéo/thả (chỉ là giao diện mẫu)
  const words = matches.map((m) => m.word).sort(() => Math.random() - 0.5);
  const definitions = matches
    .map((m) => m.definition)
    .sort(() => Math.random() - 0.5);

  return (
    <div className="min-h-screen bg-gradient-to-br from-green-50 to-blue-50 p-6">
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
          🎲 Vocabulary Match
        </h1>
        <p className="text-gray-600 mb-6 border-b pb-4">
          Kéo từ tiếng Anh khớp với định nghĩa tiếng Việt tương ứng. (Beginner)
        </p>

        {/* Khu vực trò chơi */}
        <div className="grid grid-cols-2 gap-6 p-4 bg-gray-50 rounded-lg border border-gray-200">
          {/* Cột Từ Vựng */}
          <div className="space-y-4">
            <h3 className="font-semibold text-lg text-green-700">Từ Vựng</h3>
            {words.map((word, index) => (
              <div
                key={index}
                className="bg-white p-4 rounded-lg shadow-md border-l-4 border-green-500 cursor-pointer hover:bg-green-50 transition-colors"
              >
                {word}
              </div>
            ))}
          </div>

          {/* Cột Định Nghĩa */}
          <div className="space-y-4">
            <h3 className="font-semibold text-lg text-blue-700">Định Nghĩa</h3>
            {definitions.map((def, index) => (
              <div
                key={index}
                className="bg-white p-4 rounded-lg shadow-md border-r-4 border-blue-500"
              >
                {def}
              </div>
            ))}
          </div>
        </div>

        <div className="mt-8 flex justify-between items-center">
          <div className="text-xl font-bold text-gray-700">
            Thời gian: <span className="text-red-600">00:58</span>
          </div>
          <button className="px-6 py-3 bg-indigo-600 text-white font-semibold rounded-lg shadow-md hover:bg-indigo-700 transition-colors">
            Kiểm tra kết quả
          </button>
        </div>
      </div>
    </div>
  );
}

export default VocabularyMatchGame;
