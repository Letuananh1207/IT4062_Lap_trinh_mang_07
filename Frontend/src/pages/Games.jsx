import React from "react";
import { useNavigate } from "react-router-dom"; // 🎉 Import useNavigate

// Dữ liệu mẫu về các trò chơi - đã thêm màu sắc cho mỗi game
const gameData = [
  {
    id: 1,
    title: "Vocabulary Match",
    description:
      "Ghép từ vựng với định nghĩa hoặc hình ảnh tương ứng. Tăng tốc độ phản xạ từ vựng.",
    level: "Beginner",
    path: "/games/match",
    icon: "🎲",
    color: "bg-gradient-to-br from-blue-500 to-blue-600",
  },
  {
    id: 2,
    title: "Grammar Race",
    description:
      "Hoàn thành câu đúng ngữ pháp trong thời gian giới hạn. Thử thách Present Simple, Past Tense...",
    level: "Intermediate",
    path: "/games/grammar-race",
    icon: "🏎️",
    color: "bg-gradient-to-br from-purple-500 to-purple-600",
  },
  {
    id: 3,
    title: "Word Scramble",
    description:
      "Sắp xếp lại các chữ cái lộn xộn để tạo thành từ tiếng Anh có nghĩa.",
    level: "Beginner",
    path: "/games/scramble",
    icon: "🧩",
    color: "bg-gradient-to-br from-green-500 to-green-600",
  },
  {
    id: 4,
    title: "Idiom Quiz",
    description:
      "Kiểm tra kiến thức của bạn về các thành ngữ và cụm từ tiếng Anh thông dụng.",
    level: "Advanced",
    path: "/games/idiom-quiz",
    icon: "🧠",
    color: "bg-gradient-to-br from-orange-500 to-orange-600",
  },
];

// Component Badge hiển thị cấp độ
const LevelBadge = ({ level }) => {
  const badges = {
    Beginner: "bg-blue-100 text-blue-700",
    Intermediate: "bg-purple-100 text-purple-700",
    Advanced: "bg-orange-100 text-orange-700",
  };
  const className = badges[level] || "bg-gray-100 text-gray-700";
  return (
    <span className={`px-3 py-1 rounded-full text-xs font-medium ${className}`}>
      {level}
    </span>
  );
};

// Component Game Card ĐÃ CẬP NHẬT
const GameCard = ({ game }) => {
  const navigate = useNavigate(); // Khởi tạo hook useNavigate

  // Hàm xử lý khi nhấn nút "Bắt đầu chơi ngay"
  const handleStartGame = () => {
    navigate(game.path);
  };

  return (
    <div className="bg-white rounded-xl shadow-lg hover:shadow-2xl transition-all duration-300 overflow-hidden border border-gray-100 hover:-translate-y-1">
      <div className={`p-6 flex items-start gap-4 ${game.color} text-white`}>
        <div className="text-4xl">{game.icon}</div>
        <div className="flex-1">
          <h3 className="text-xl font-bold mb-2">{game.title}</h3>
          <LevelBadge level={game.level} />
        </div>
      </div>
      <div className="p-6">
        <p className="text-gray-600 mb-4 min-h-[60px]">{game.description}</p>
        <button
          onClick={handleStartGame} // 🎉 Gán sự kiện click
          className="w-full py-3 px-4 text-white font-semibold rounded-lg bg-gradient-to-r from-blue-600 to-purple-600 hover:from-blue-700 hover:to-purple-700 transition-all shadow-md hover:shadow-lg"
        >
          Bắt đầu chơi ngay
        </button>
      </div>
    </div>
  );
};

function Games() {
  return (
    <div className="min-h-screen bg-gradient-to-br from-gray-50 to-blue-50 p-6">
      <div className="max-w-7xl mx-auto">
        {/* Header */}
        <div className="mb-12 text-center">
          <h1 className="text-5xl font-extrabold text-gray-900 mb-3">
            🕹️ Khu Vực Trò Chơi Học Tập
          </h1>
          <p className="text-xl text-gray-600">
            Học tiếng Anh thật thú vị thông qua các trò chơi tương tác.
          </p>
        </div>

        {/* Game Grid - Responsive grid layout */}
        <div className="grid grid-cols-1 sm:grid-cols-2 lg:grid-cols-3 xl:grid-cols-4 gap-6">
          {gameData.map((game) => (
            <GameCard key={game.id} game={game} />
          ))}
        </div>

        {/* Footer Info */}
        <div className="mt-12 text-center">
          <p className="text-gray-500 text-sm">
            💡 Mẹo: Chơi 15 phút mỗi ngày để cải thiện kỹ năng tiếng Anh hiệu
            quả!
          </p>
        </div>
      </div>
    </div>
  );
}

export default Games;
