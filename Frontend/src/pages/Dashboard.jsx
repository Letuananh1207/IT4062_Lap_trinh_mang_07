import { useState } from "react";

// Component con đơn giản để hiển thị nội dung phụ (bài học phụ/bài tập)
const SubContentItem = ({ item, isExercise }) => {
  const actionText = isExercise ? "Bắt đầu làm bài" : "Bắt đầu học";
  const completedActionText = isExercise ? "Xem điểm" : "Xem lại";
  const completedActionClass =
    "px-3 py-1 bg-blue-500 text-white rounded hover:bg-blue-600 transition-colors text-xs font-medium";
  const pendingActionClass =
    "px-3 py-1 bg-indigo-500 text-white rounded hover:bg-indigo-600 transition-colors text-xs font-medium";

  return (
    <li className="flex justify-between items-center py-2 px-4 border-b border-gray-100 last:border-b-0 hover:bg-gray-50 transition-colors">
      <div className="flex-1 min-w-0">
        <p className="text-sm font-medium text-gray-700 truncate">
          {item.name}
        </p>
      </div>
      <div className="flex items-center space-x-3">
        <button
          className={
            item.status === "completed"
              ? completedActionClass
              : pendingActionClass
          }
        >
          {item.status === "completed" ? completedActionText : actionText}
        </button>
      </div>
    </li>
  );
};

function Dashboard() {
  const [activeTab, setActiveTab] = useState("lessons");
  const [openLessons, setOpenLessons] = useState([]);

  // Hàm toggle bài học
  const toggleLesson = (id) => {
    setOpenLessons((prev) =>
      prev.includes(id)
        ? prev.filter((lessonId) => lessonId !== id)
        : [...prev, id]
    );
  };

  // Dữ liệu mẫu (Giữ nguyên)
  const lessons = [
    {
      id: 1,
      title: "Basic Greetings & Introductions",
      status: "completed",
      level: "Beginner",
      subLessons: [
        { id: 101, name: "Saying Hello", status: "completed" },
        { id: 102, name: "Introducing Yourself", status: "completed" },
        { id: 103, name: "Common Greetings", status: "completed" },
      ],
      exercises: [
        { id: 201, name: "Greeting Practice Quiz", status: "completed" },
        { id: 202, name: "Introduction Dialogue", status: "completed" },
      ],
    },
    {
      id: 2,
      title: "Present Simple Tense",
      status: "not-started",
      level: "Beginner",
      subLessons: [
        { id: 104, name: "Positive Sentences", status: "not-started" },
        { id: 105, name: "Negative Sentences", status: "not-started" },
        { id: 106, name: "Questions in Present Simple", status: "not-started" },
      ],
      exercises: [
        { id: 203, name: "Fill in the Blanks", status: "not-started" },
        { id: 204, name: "Sentence Formation", status: "not-started" },
        { id: 205, name: "Grammar Test", status: "not-started" },
      ],
    },
    {
      id: 3,
      title: "Common Phrasal Verbs",
      status: "not-started",
      level: "Intermediate",
      subLessons: [
        { id: 107, name: "Phrasal Verbs with Get", status: "not-started" },
        { id: 108, name: "Phrasal Verbs with Take", status: "not-started" },
        { id: 109, name: "Phrasal Verbs with Put", status: "not-started" },
      ],
      exercises: [
        { id: 206, name: "Match Phrasal Verbs", status: "not-started" },
        { id: 207, name: "Use in Context", status: "not-started" },
      ],
    },
    {
      id: 4,
      title: "Business English Vocabulary",
      status: "not-started",
      level: "Intermediate",
      subLessons: [
        { id: 110, name: "Meeting Vocabulary", status: "not-started" },
        { id: 111, name: "Email Writing", status: "not-started" },
        { id: 112, name: "Presentation Skills", status: "not-started" },
      ],
      exercises: [
        { id: 208, name: "Business Terms Quiz", status: "not-started" },
        { id: 209, name: "Email Writing Task", status: "not-started" },
      ],
    },
    {
      id: 5,
      title: "Advanced Grammar & Writing",
      status: "not-started",
      level: "Advanced",
      subLessons: [
        { id: 113, name: "Complex Sentences", status: "not-started" },
        { id: 114, name: "Academic Writing", status: "not-started" },
        { id: 115, name: "Advanced Punctuation", status: "not-started" },
      ],
      exercises: [
        { id: 210, name: "Essay Writing", status: "not-started" },
        { id: 211, name: "Grammar Analysis", status: "not-started" },
      ],
    },
  ];

  // Dữ liệu mẫu cho bài tập tiếng Anh (Giữ nguyên)
  const exercises = [
    {
      id: 1,
      title: "Grammar Quiz: Articles (a, an, the)",
      status: "completed",
    },
    {
      id: 2,
      title: "Listening Practice: Daily Conversation",
      status: "not-started",
    },
    {
      id: 3,
      title: "Reading Comprehension: News Article",
      status: "not-started",
    },
    {
      id: 4,
      title: "Speaking Test: Job Interview Simulation",
      status: "not-started",
    },
    {
      id: 5,
      title: "Writing Task: Formal Email",
      status: "not-started",
    },
  ];

  // Hàm tiện ích (Giữ nguyên)
  const getLevelBadge = (level) => {
    const badges = {
      Beginner: "bg-blue-100 text-blue-700",
      Intermediate: "bg-purple-100 text-purple-700",
      Advanced: "bg-orange-100 text-orange-700",
    };
    return (
      <span
        className={`px-2 py-1 rounded text-xs font-medium ${badges[level]}`}
      >
        {level}
      </span>
    );
  };

  return (
    <div className="min-h-screen bg-gradient-to-br from-blue-50 via-indigo-50 to-purple-50 p-6">
      {/* Header */}
      <div className="mb-8 text-center">
        <h1 className="text-4xl font-bold text-gray-800 mb-2">
          🇬🇧 English Learning Dashboard
        </h1>
        <p className="text-gray-600">Tiến độ học tiếng Anh của bạn</p>
      </div>

      {/* Main Content Card */}
      <div className="max-w-6xl mx-auto bg-white rounded-2xl shadow-xl overflow-hidden">
        {/* Tabs */}
        <div className="flex border-b border-gray-200 bg-gray-50">
          <button
            onClick={() => setActiveTab("lessons")}
            className={`flex-1 py-4 px-6 text-center font-semibold transition-all duration-200 ${
              activeTab === "lessons"
                ? "bg-white text-blue-600 border-b-2 border-blue-600"
                : "text-gray-600 hover:text-gray-900 hover:bg-gray-100"
            }`}
          >
            <div className="flex items-center justify-center gap-2">
              <svg
                className="w-5 h-5"
                fill="none"
                stroke="currentColor"
                viewBox="0 0 24 24"
              >
                <path
                  strokeLinecap="round"
                  strokeLinejoin="round"
                  strokeWidth={2}
                  d="M12 6.253v13m0-13C10.832 5.477 9.246 5 7.5 5S4.168 5.477 3 6.253v13C4.168 18.477 5.754 18 7.5 18s3.332.477 4.5 1.253m0-13C13.168 5.477 14.754 5 16.5 5c1.747 0 3.332.477 4.5 1.253v13C19.832 18.477 18.247 18 16.5 18c-1.746 0-3.332.477-4.5 1.253"
                />
              </svg>
              Bài học
            </div>
          </button>
          <button
            onClick={() => setActiveTab("exercises")}
            className={`flex-1 py-4 px-6 text-center font-semibold transition-all duration-200 ${
              activeTab === "exercises"
                ? "bg-white text-blue-600 border-b-2 border-blue-600"
                : "text-gray-600 hover:text-gray-900 hover:bg-gray-100"
            }`}
          >
            <div className="flex items-center justify-center gap-2">
              <svg
                className="w-5 h-5"
                fill="none"
                stroke="currentColor"
                viewBox="0 0 24 24"
              >
                <path
                  strokeLinecap="round"
                  strokeLinejoin="round"
                  strokeWidth={2}
                  d="M9 12h6m-6 4h6m2 5H7a2 2 0 01-2-2V5a2 2 0 012-2h5.586a1 1 0 01.707.293l5.414 5.414a1 1 0 01.293.707V19a2 2 0 01-2 2z"
                />
              </svg>
              Bài tập
            </div>
          </button>
        </div>

        {/* Content */}
        <div className="p-6">
          {/* Tab Bài học */}
          {activeTab === "lessons" && (
            <div className="space-y-4">
              {lessons.map((lesson) => (
                <div
                  key={lesson.id}
                  className="border border-gray-200 rounded-lg overflow-hidden transition-all duration-200"
                >
                  <div
                    className="flex items-start justify-between p-5 bg-white hover:bg-gray-50 transition-colors cursor-pointer"
                    onClick={() => toggleLesson(lesson.id)}
                  >
                    <div className="flex-1">
                      <div className="flex items-center gap-2 mb-2">
                        <h3 className="text-lg font-semibold text-gray-800">
                          {lesson.title}
                        </h3>
                        {getLevelBadge(lesson.level)}
                      </div>
                    </div>
                    <div className="flex items-center gap-3">
                      <svg
                        className={`w-5 h-5 text-gray-500 transition-transform duration-200 ${
                          openLessons.includes(lesson.id)
                            ? "rotate-180"
                            : "rotate-0"
                        }`}
                        fill="none"
                        stroke="currentColor"
                        viewBox="0 0 24 24"
                      >
                        <path
                          strokeLinecap="round"
                          strokeLinejoin="round"
                          strokeWidth={2}
                          d="M19 9l-7 7-7-7"
                        />
                      </svg>
                    </div>
                  </div>

                  {/* Chi tiết Bài học (Sublessons và Exercises) */}
                  {openLessons.includes(lesson.id) && (
                    <div className="p-5 pt-0 bg-white border-t border-gray-100">
                      {/* Danh sách Sublessons: ĐÃ BỎ TIÊU ĐỀ "Bài học phụ" */}
                      <ul
                        className={`divide-y divide-gray-100 border border-gray-300 rounded-lg ${
                          lesson.exercises.length > 0 ? "mb-4" : ""
                        }`}
                      >
                        {lesson.subLessons.length > 0 ? (
                          lesson.subLessons.map((subLesson) => (
                            <SubContentItem
                              key={subLesson.id}
                              item={subLesson}
                              isExercise={false}
                            />
                          ))
                        ) : (
                          <li className="py-2 px-4 text-sm text-gray-500">
                            Không có bài học phụ.
                          </li>
                        )}
                      </ul>

                      {/* Danh sách Exercises (Giữ nguyên tiêu đề) */}
                      {lesson.exercises.length > 0 && (
                        <>
                          <h4 className="text-md font-semibold text-purple-600 mb-2 border-b pb-1">
                            Bài tập ({lesson.exercises.length})
                          </h4>
                          <ul className="divide-y divide-gray-100 border border-gray-300 rounded-lg">
                            {lesson.exercises.map((exercise) => (
                              <SubContentItem
                                key={exercise.id}
                                item={exercise}
                                isExercise={true}
                              />
                            ))}
                          </ul>
                        </>
                      )}
                    </div>
                  )}

                  {/* Nút Bắt đầu/Xem lại cho Bài học chính */}
                  {/* {!openLessons.includes(lesson.id) && (
                    <div className="px-5 pb-5 pt-0">
                      {lesson.status === "completed" ? (
                        <button className="px-4 py-2 bg-blue-600 text-white rounded-lg hover:bg-blue-700 transition-colors text-sm font-medium">
                          Xem lại Bài học
                        </button>
                      ) : (
                        <button className="px-4 py-2 bg-gradient-to-r from-blue-600 to-purple-600 text-white rounded-lg hover:from-blue-700 hover:to-purple-700 transition-all text-sm font-medium shadow-md hover:shadow-lg">
                          Bắt đầu Bài học
                        </button>
                      )}
                    </div>
                  )} */}
                </div>
              ))}
            </div>
          )}

          {/* Tab Bài tập (Giữ nguyên) */}
          {activeTab === "exercises" && (
            <div className="space-y-4">
              {exercises.map((exercise) => (
                <div
                  key={exercise.id}
                  className="border border-gray-200 rounded-lg p-5 hover:shadow-md transition-all duration-200 hover:border-blue-300"
                >
                  <div className="flex items-start justify-between mb-3">
                    <div className="flex-1">
                      <h3 className="text-lg font-semibold text-gray-800 mb-2">
                        {exercise.title}
                      </h3>
                    </div>
                  </div>

                  {exercise.status === "completed" ? (
                    <div className="flex items-center gap-3">
                      <button className="px-4 py-2 bg-blue-600 text-white rounded-lg hover:bg-blue-700 transition-colors text-sm font-medium">
                        Xem điểm
                      </button>
                    </div>
                  ) : (
                    <button className="px-4 py-2 bg-gradient-to-r from-blue-600 to-purple-600 text-white rounded-lg hover:from-blue-700 hover:to-purple-700 transition-all text-sm font-medium shadow-md hover:shadow-lg">
                      Bắt đầu làm bài
                    </button>
                  )}
                </div>
              ))}
            </div>
          )}
        </div>
      </div>
    </div>
  );
}

export default Dashboard;
