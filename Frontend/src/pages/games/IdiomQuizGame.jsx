import React, { useState } from "react";
import { Link } from "react-router-dom";

function IdiomQuizGame() {
  const [result, setResult] = useState(null); // null, 'correct', or 'incorrect'

  const quizItem = {
    idiom: "Bite the bullet",
    context: "Despite the pain, he had to...",
    options: [
      "Đấu tranh cho những gì mình tin",
      "Cắn một viên thuốc giảm đau",
      "Chấp nhận một tình huống khó khăn/khó chịu",
      "Buông xuôi mọi việc",
    ],
    answer: "Chấp nhận một tình huống khó khăn/khó chịu",
  };

  const handleSelectOption = (option) => {
    if (option === quizItem.answer) {
      setResult("correct");
    } else {
      setResult("incorrect");
    }
  };

  return (
    <div className="min-h-screen bg-gradient-to-br from-indigo-50 to-purple-50 p-6">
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
          🧠 Idiom Quiz
        </h1>
        <p className="text-gray-600 mb-6 border-b pb-4">
          Chọn ý nghĩa đúng của thành ngữ tiếng Anh. (Advanced)
        </p>

        {/* Khu vực Thành ngữ */}
        <div className="p-8 bg-indigo-50 rounded-xl border border-indigo-300 mb-6 shadow-md">
          <p className="text-lg text-indigo-700 mb-2">
            Trong câu: <span className="italic">"{quizItem.context}"</span>
          </p>
          <h3 className="text-3xl font-extrabold text-indigo-800">
            Thành ngữ: "{quizItem.idiom}"
          </h3>
        </div>

        {/* Khu vực Trả lời */}
        <div className="space-y-4">
          <p className="font-semibold text-gray-700 text-lg">
            Ý nghĩa của thành ngữ này là gì?
          </p>
          {quizItem.options.map((option, index) => (
            <button
              key={index}
              onClick={() => handleSelectOption(option)}
              disabled={result !== null} // Tắt nút sau khi trả lời
              className={`w-full text-left p-4 rounded-lg border transition-all font-medium text-gray-800 
                                ${
                                  result === null
                                    ? "bg-white hover:bg-purple-50 hover:border-purple-400"
                                    : result === "correct" &&
                                      option === quizItem.answer
                                    ? "bg-green-100 border-green-500 shadow-lg"
                                    : result === "incorrect" &&
                                      option === quizItem.answer
                                    ? "bg-green-100 border-green-500" // Hiển thị đáp án đúng
                                    : result === "incorrect" &&
                                      option !== quizItem.answer
                                    ? "bg-red-50 border-red-300"
                                    : "bg-white border-gray-200"
                                }`}
            >
              {option}
            </button>
          ))}
        </div>

        {/* Kết quả */}
        {result && (
          <div
            className={`mt-6 p-4 rounded-lg text-center ${
              result === "correct"
                ? "bg-green-500 text-white"
                : "bg-red-500 text-white"
            }`}
          >
            <p className="text-xl font-bold">
              {result === "correct" ? "✅ Chính xác!" : "❌ Sai rồi."}
            </p>
            {result === "incorrect" && (
              <p className="text-sm mt-1">
                Đáp án đúng là: "{quizItem.answer}"
              </p>
            )}
            <button
              className="mt-3 px-4 py-2 bg-white text-gray-800 rounded-full font-semibold hover:bg-gray-200"
              onClick={() => setResult(null)}
            >
              Thành ngữ tiếp theo
            </button>
          </div>
        )}
      </div>
    </div>
  );
}

export default IdiomQuizGame;
