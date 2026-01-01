import React, { useState } from "react";
import { Link } from "react-router-dom";

function GrammarRaceGame() {
  const [currentQuestion, setCurrentQuestion] = useState(0);
  const [score, setScore] = useState(0);
  const totalTime = 60; // 60 giây cho cuộc đua

  const questions = [
    {
      id: 1,
      text: "She ___ to the gym every day.",
      options: ["go", "goes", "going"],
      answer: "goes",
    },
    {
      id: 2,
      text: "They ___ playing football when it started raining.",
      options: ["was", "were", "are"],
      answer: "were",
    },
    {
      id: 3,
      text: "If I had known, I ___ helped you.",
      options: ["will have", "would have", "would"],
      answer: "would have",
    },
  ];

  const handleAnswer = (selectedOption) => {
    if (selectedOption === questions[currentQuestion].answer) {
      setScore((prev) => prev + 1);
    }
    if (currentQuestion < questions.length - 1) {
      setCurrentQuestion((prev) => prev + 1);
    } else {
      // Kết thúc game (logic kết thúc thực tế sẽ phức tạp hơn)
      alert(
        `Game Over! Bạn đạt được ${
          score + (selectedOption === questions[currentQuestion].answer ? 1 : 0)
        }/${questions.length} điểm.`
      );
    }
  };

  const q = questions[currentQuestion];

  return (
    <div className="min-h-screen bg-gradient-to-br from-red-50 to-pink-50 p-6">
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
          🏎️ Grammar Race
        </h1>
        <p className="text-gray-600 mb-6 border-b pb-4">
          Chọn đáp án đúng nhanh nhất có thể! Ngữ pháp cơ bản. (Intermediate)
        </p>

        {/* Khu vực Trạng thái */}
        <div className="flex justify-between items-center p-4 mb-6 bg-red-100 rounded-lg shadow-inner border border-red-300">
          <div className="text-lg font-semibold text-red-700">
            Thời gian còn lại: <span className="font-extrabold">--:--</span> (Mô
            phỏng)
          </div>
          <div className="text-lg font-semibold text-gray-700">
            Điểm:{" "}
            <span className="font-extrabold">
              {score}/{questions.length}
            </span>
          </div>
        </div>

        {/* Khu vực Câu hỏi */}
        <div className="bg-white p-6 border rounded-lg shadow-md">
          <p className="text-xl font-medium text-gray-800 mb-4">
            Câu {currentQuestion + 1}/{questions.length}: {q.text}
          </p>

          <div className="space-y-3">
            {q.options.map((option, index) => (
              <button
                key={index}
                onClick={() => handleAnswer(option)}
                className="w-full text-left p-4 rounded-lg border border-gray-200 bg-gray-50 hover:bg-red-50 hover:border-red-400 transition-colors font-medium text-gray-700 shadow-sm"
              >
                {option}
              </button>
            ))}
          </div>
        </div>

        <div className="mt-6 text-center">
          <p className="text-sm text-gray-500">
            Hoàn thành {questions.length} câu hỏi để kết thúc cuộc đua!
          </p>
        </div>
      </div>
    </div>
  );
}

export default GrammarRaceGame;
