-- =====================================================
-- DATABASE SCHEMA CHO HỆ THỐNG HỌC TIẾNG ANH
-- =====================================================

-- Tạo database
CREATE DATABASE IF NOT EXISTS english_learning_system
CHARACTER SET utf8mb4
COLLATE utf8mb4_unicode_ci;

USE english_learning_system;

-- =====================================================
-- QUẢN LÝ NGƯỜI DÙNG VÀ XÁC THỰC
-- =====================================================

-- Bảng người dùng
CREATE TABLE users (
    user_id INT PRIMARY KEY AUTO_INCREMENT,
    username VARCHAR(50) UNIQUE NOT NULL,
    password_hash VARCHAR(255) NOT NULL,
    email VARCHAR(100) UNIQUE NOT NULL,
    full_name VARCHAR(100),
    role ENUM('student', 'teacher', 'admin') DEFAULT 'student',
    english_level ENUM('beginner', 'intermediate', 'advanced') DEFAULT 'beginner',
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    last_login TIMESTAMP NULL,
    is_active BOOLEAN DEFAULT TRUE,
    INDEX idx_username (username),
    INDEX idx_email (email),
    INDEX idx_role (role)
) ENGINE=InnoDB;

-- Bảng log đăng nhập
CREATE TABLE login_logs (
    log_id INT PRIMARY KEY AUTO_INCREMENT,
    user_id INT NOT NULL,
    login_time TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    ip_address VARCHAR(45),
    status ENUM('success', 'failed') DEFAULT 'success',
    FOREIGN KEY (user_id) REFERENCES users(user_id) ON DELETE CASCADE,
    INDEX idx_user_login (user_id, login_time)
) ENGINE=InnoDB;

-- =====================================================
-- QUẢN LÝ NỘI DUNG HỌC TẬP
-- =====================================================

-- Bảng chủ đề
CREATE TABLE topics (
    topic_id INT PRIMARY KEY AUTO_INCREMENT,
    topic_name VARCHAR(100) NOT NULL,
    description TEXT,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    INDEX idx_topic_name (topic_name)
) ENGINE=InnoDB;

-- Bảng bài học
CREATE TABLE lessons (
    lesson_id INT PRIMARY KEY AUTO_INCREMENT,
    topic_id INT NOT NULL,
    lesson_title VARCHAR(200) NOT NULL,
    lesson_level ENUM('beginner', 'intermediate', 'advanced') NOT NULL,
    lesson_order INT DEFAULT 0,

    -- Nội dung học
    video_url VARCHAR(500),
    audio_url VARCHAR(500),
    reading_text TEXT,
    vocabulary_content TEXT,
    grammar_content TEXT,

    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
    is_active BOOLEAN DEFAULT TRUE,

    FOREIGN KEY (topic_id) REFERENCES topics(topic_id) ON DELETE CASCADE,
    INDEX idx_topic_level (topic_id, lesson_level),
    INDEX idx_lesson_order (lesson_order)
) ENGINE=InnoDB;

-- Bảng từ vựng
CREATE TABLE vocabulary (
    vocab_id INT PRIMARY KEY AUTO_INCREMENT,
    lesson_id INT NOT NULL,
    word VARCHAR(100) NOT NULL,
    pronunciation VARCHAR(100),
    meaning TEXT NOT NULL,
    example_sentence TEXT,
    audio_url VARCHAR(500),
    image_url VARCHAR(500),
    FOREIGN KEY (lesson_id) REFERENCES lessons(lesson_id) ON DELETE CASCADE,
    INDEX idx_lesson (lesson_id)
) ENGINE=InnoDB;

-- =====================================================
-- QUẢN LÝ BÀI KIỂM TRA
-- =====================================================

-- Bảng bài kiểm tra
CREATE TABLE tests (
    test_id INT PRIMARY KEY AUTO_INCREMENT,
    lesson_id INT,
    test_title VARCHAR(200) NOT NULL,
    test_type ENUM('quiz', 'fill_blank', 'arrange_sentence', 'mixed') DEFAULT 'mixed',
    duration_minutes INT DEFAULT 30,
    passing_score DECIMAL(5,2) DEFAULT 70.00,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    is_active BOOLEAN DEFAULT TRUE,
    FOREIGN KEY (lesson_id) REFERENCES lessons(lesson_id) ON DELETE SET NULL,
    INDEX idx_lesson_test (lesson_id)
) ENGINE=InnoDB;

-- Bảng câu hỏi kiểm tra
CREATE TABLE test_questions (
    question_id INT PRIMARY KEY AUTO_INCREMENT,
    test_id INT NOT NULL,
    question_type ENUM('multiple_choice', 'fill_blank', 'arrange_sentence') NOT NULL,
    question_text TEXT NOT NULL,
    question_order INT DEFAULT 0,

    -- Dành cho trắc nghiệm
    option_a VARCHAR(500),
    option_b VARCHAR(500),
    option_c VARCHAR(500),
    option_d VARCHAR(500),

    correct_answer TEXT NOT NULL,
    explanation TEXT,
    points DECIMAL(5,2) DEFAULT 1.00,

    FOREIGN KEY (test_id) REFERENCES tests(test_id) ON DELETE CASCADE,
    INDEX idx_test_question (test_id, question_order)
) ENGINE=InnoDB;

-- Bảng kết quả kiểm tra
CREATE TABLE test_results (
    result_id INT PRIMARY KEY AUTO_INCREMENT,
    user_id INT NOT NULL,
    test_id INT NOT NULL,
    score DECIMAL(5,2) NOT NULL,
    total_questions INT NOT NULL,
    correct_answers INT NOT NULL,
    start_time TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    end_time TIMESTAMP NULL,
    status ENUM('in_progress', 'completed', 'expired') DEFAULT 'in_progress',

    FOREIGN KEY (user_id) REFERENCES users(user_id) ON DELETE CASCADE,
    FOREIGN KEY (test_id) REFERENCES tests(test_id) ON DELETE CASCADE,
    INDEX idx_user_test (user_id, test_id),
    INDEX idx_score (score)
) ENGINE=InnoDB;

-- Bảng chi tiết câu trả lời
CREATE TABLE test_answers (
    answer_id INT PRIMARY KEY AUTO_INCREMENT,
    result_id INT NOT NULL,
    question_id INT NOT NULL,
    user_answer TEXT,
    is_correct BOOLEAN DEFAULT FALSE,
    points_earned DECIMAL(5,2) DEFAULT 0.00,

    FOREIGN KEY (result_id) REFERENCES test_results(result_id) ON DELETE CASCADE,
    FOREIGN KEY (question_id) REFERENCES test_questions(question_id) ON DELETE CASCADE,
    INDEX idx_result (result_id)
) ENGINE=InnoDB;

-- =====================================================
-- QUẢN LÝ BÀI TẬP
-- =====================================================

-- Bảng bài tập
CREATE TABLE exercises (
    exercise_id INT PRIMARY KEY AUTO_INCREMENT,
    lesson_id INT,
    exercise_title VARCHAR(200) NOT NULL,
    exercise_type ENUM('rewrite_sentence', 'write_paragraph', 'speaking') NOT NULL,
    instruction TEXT NOT NULL,
    reference_answer TEXT,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    is_active BOOLEAN DEFAULT TRUE,

    FOREIGN KEY (lesson_id) REFERENCES lessons(lesson_id) ON DELETE SET NULL,
    INDEX idx_lesson_exercise (lesson_id, exercise_type)
) ENGINE=InnoDB;

-- Bảng bài làm của học sinh
CREATE TABLE student_exercises (
    submission_id INT PRIMARY KEY AUTO_INCREMENT,
    user_id INT NOT NULL,
    exercise_id INT NOT NULL,
    submission_content TEXT,
    audio_file_path VARCHAR(500), -- Cho bài nói
    submitted_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,

    -- Chấm điểm
    score DECIMAL(5,2),
    teacher_comment TEXT,
    graded_by INT, -- user_id của giáo viên
    graded_at TIMESTAMP NULL,

    FOREIGN KEY (user_id) REFERENCES users(user_id) ON DELETE CASCADE,
    FOREIGN KEY (exercise_id) REFERENCES exercises(exercise_id) ON DELETE CASCADE,
    FOREIGN KEY (graded_by) REFERENCES users(user_id) ON DELETE SET NULL,
    INDEX idx_user_exercise (user_id, exercise_id),
    INDEX idx_graded (graded_at)
) ENGINE=InnoDB;

-- =====================================================
-- QUẢN LÝ TRÒ CHƠI
-- =====================================================

-- Bảng loại trò chơi
CREATE TABLE game_types (
    game_type_id INT PRIMARY KEY AUTO_INCREMENT,
    game_name VARCHAR(100) NOT NULL,
    game_description TEXT,
    game_code ENUM('word_match', 'sentence_match', 'picture_match') NOT NULL UNIQUE
) ENGINE=InnoDB;

-- Bảng trò chơi
CREATE TABLE games (
    game_id INT PRIMARY KEY AUTO_INCREMENT,
    game_type_id INT NOT NULL,
    lesson_id INT,
    game_title VARCHAR(200) NOT NULL,
    difficulty_level ENUM('beginner', 'intermediate', 'advanced') NOT NULL,
    created_by INT, -- Admin user_id
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    is_active BOOLEAN DEFAULT TRUE,

    FOREIGN KEY (game_type_id) REFERENCES game_types(game_type_id) ON DELETE CASCADE,
    FOREIGN KEY (lesson_id) REFERENCES lessons(lesson_id) ON DELETE SET NULL,
    FOREIGN KEY (created_by) REFERENCES users(user_id) ON DELETE SET NULL,
    INDEX idx_game_type_level (game_type_id, difficulty_level)
) ENGINE=InnoDB;

-- Bảng nội dung ghép từ
CREATE TABLE word_match_items (
    item_id INT PRIMARY KEY AUTO_INCREMENT,
    game_id INT NOT NULL,
    word_english VARCHAR(100) NOT NULL,
    word_vietnamese VARCHAR(100) NOT NULL,
    audio_url VARCHAR(500),

    FOREIGN KEY (game_id) REFERENCES games(game_id) ON DELETE CASCADE,
    INDEX idx_game (game_id)
) ENGINE=InnoDB;

-- Bảng nội dung ghép câu
CREATE TABLE sentence_match_items (
    item_id INT PRIMARY KEY AUTO_INCREMENT,
    game_id INT NOT NULL,
    sentence_part1 TEXT NOT NULL,
    sentence_part2 TEXT NOT NULL,

    FOREIGN KEY (game_id) REFERENCES games(game_id) ON DELETE CASCADE,
    INDEX idx_game (game_id)
) ENGINE=InnoDB;

-- Bảng nội dung ghép tranh
CREATE TABLE picture_match_items (
    item_id INT PRIMARY KEY AUTO_INCREMENT,
    game_id INT NOT NULL,
    word VARCHAR(100) NOT NULL,
    image_url VARCHAR(500) NOT NULL,
    audio_url VARCHAR(500),

    FOREIGN KEY (game_id) REFERENCES games(game_id) ON DELETE CASCADE,
    INDEX idx_game (game_id)
) ENGINE=InnoDB;

-- Bảng kết quả chơi game
CREATE TABLE game_scores (
    score_id INT PRIMARY KEY AUTO_INCREMENT,
    user_id INT NOT NULL,
    game_id INT NOT NULL,
    score INT NOT NULL,
    time_taken_seconds INT,
    played_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,

    FOREIGN KEY (user_id) REFERENCES users(user_id) ON DELETE CASCADE,
    FOREIGN KEY (game_id) REFERENCES games(game_id) ON DELETE CASCADE,
    INDEX idx_user_game (user_id, game_id),
    INDEX idx_high_score (game_id, score DESC)
) ENGINE=InnoDB;

-- =====================================================
-- QUẢN LÝ CHAT
-- =====================================================

-- Bảng phòng chat
CREATE TABLE chat_rooms (
    room_id INT PRIMARY KEY AUTO_INCREMENT,
    room_name VARCHAR(100),
    room_type ENUM('private', 'group', 'teacher_student') DEFAULT 'private',
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    is_active BOOLEAN DEFAULT TRUE
) ENGINE=InnoDB;

-- Bảng thành viên phòng chat
CREATE TABLE chat_room_members (
    member_id INT PRIMARY KEY AUTO_INCREMENT,
    room_id INT NOT NULL,
    user_id INT NOT NULL,
    joined_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,

    FOREIGN KEY (room_id) REFERENCES chat_rooms(room_id) ON DELETE CASCADE,
    FOREIGN KEY (user_id) REFERENCES users(user_id) ON DELETE CASCADE,
    UNIQUE KEY unique_room_user (room_id, user_id),
    INDEX idx_user_rooms (user_id)
) ENGINE=InnoDB;

-- Bảng tin nhắn
CREATE TABLE messages (
    message_id INT PRIMARY KEY AUTO_INCREMENT,
    room_id INT NOT NULL,
    sender_id INT NOT NULL,
    message_content TEXT NOT NULL,
    message_type ENUM('text', 'file', 'voice') DEFAULT 'text',
    file_path VARCHAR(500),
    sent_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    is_read BOOLEAN DEFAULT FALSE,

    FOREIGN KEY (room_id) REFERENCES chat_rooms(room_id) ON DELETE CASCADE,
    FOREIGN KEY (sender_id) REFERENCES users(user_id) ON DELETE CASCADE,
    INDEX idx_room_time (room_id, sent_at DESC),
    INDEX idx_sender (sender_id)
) ENGINE=InnoDB;

-- =====================================================
-- QUẢN LÝ VOICE CALL
-- =====================================================

-- Bảng lịch sử cuộc gọi
CREATE TABLE voice_calls (
    call_id INT PRIMARY KEY AUTO_INCREMENT,
    room_id INT,
    caller_id INT NOT NULL,
    receiver_id INT NOT NULL,
    call_type ENUM('voice', 'video') DEFAULT 'voice',
    start_time TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    end_time TIMESTAMP NULL,
    duration_seconds INT,
    call_status ENUM('ongoing', 'completed', 'missed', 'rejected') DEFAULT 'ongoing',

    FOREIGN KEY (room_id) REFERENCES chat_rooms(room_id) ON DELETE SET NULL,
    FOREIGN KEY (caller_id) REFERENCES users(user_id) ON DELETE CASCADE,
    FOREIGN KEY (receiver_id) REFERENCES users(user_id) ON DELETE CASCADE,
    INDEX idx_caller (caller_id, start_time),
    INDEX idx_receiver (receiver_id, start_time)
) ENGINE=InnoDB;

-- =====================================================
-- QUẢN LÝ TÀI LIỆU VÀ FILE
-- =====================================================

-- Bảng tài liệu chia sẻ
CREATE TABLE shared_files (
    file_id INT PRIMARY KEY AUTO_INCREMENT,
    lesson_id INT,
    uploaded_by INT NOT NULL,
    file_name VARCHAR(255) NOT NULL,
    file_path VARCHAR(500) NOT NULL,
    file_type VARCHAR(50),
    file_size BIGINT,
    description TEXT,
    uploaded_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    is_public BOOLEAN DEFAULT TRUE,

    FOREIGN KEY (lesson_id) REFERENCES lessons(lesson_id) ON DELETE SET NULL,
    FOREIGN KEY (uploaded_by) REFERENCES users(user_id) ON DELETE CASCADE,
    INDEX idx_lesson (lesson_id),
    INDEX idx_uploader (uploaded_by)
) ENGINE=InnoDB;

-- =====================================================
-- QUẢN LÝ PHẢN HỒI VÀ ĐÁNH GIÁ
-- =====================================================

-- Bảng phản hồi từ hệ thống
CREATE TABLE system_feedbacks (
    feedback_id INT PRIMARY KEY AUTO_INCREMENT,
    user_id INT NOT NULL,
    feedback_type ENUM('test', 'exercise', 'game', 'lesson') NOT NULL,
    reference_id INT NOT NULL, -- ID của test, exercise, game hoặc lesson
    feedback_content TEXT NOT NULL,
    score DECIMAL(5,2),
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,

    FOREIGN KEY (user_id) REFERENCES users(user_id) ON DELETE CASCADE,
    INDEX idx_user_type (user_id, feedback_type)
) ENGINE=InnoDB;

-- Bảng tiến độ học tập
CREATE TABLE learning_progress (
    progress_id INT PRIMARY KEY AUTO_INCREMENT,
    user_id INT NOT NULL,
    lesson_id INT NOT NULL,
    completion_percentage DECIMAL(5,2) DEFAULT 0.00,
    last_accessed TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
    is_completed BOOLEAN DEFAULT FALSE,

    FOREIGN KEY (user_id) REFERENCES users(user_id) ON DELETE CASCADE,
    FOREIGN KEY (lesson_id) REFERENCES lessons(lesson_id) ON DELETE CASCADE,
    UNIQUE KEY unique_user_lesson (user_id, lesson_id),
    INDEX idx_user_progress (user_id, is_completed)
) ENGINE=InnoDB;

-- =====================================================
-- QUẢN LÝ SERVER LOG
-- =====================================================

-- Bảng log tin nhắn server
CREATE TABLE server_logs (
    log_id BIGINT PRIMARY KEY AUTO_INCREMENT,
    log_type ENUM('request', 'response', 'error', 'info') NOT NULL,
    user_id INT,
    ip_address VARCHAR(45),
    request_command VARCHAR(100),
    request_data TEXT,
    response_code INT,
    response_message TEXT,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,

    FOREIGN KEY (user_id) REFERENCES users(user_id) ON DELETE SET NULL,
    INDEX idx_log_type_time (log_type, created_at DESC),
    INDEX idx_user_log (user_id, created_at DESC)
) ENGINE=InnoDB;

-- =====================================================
-- KHỞI TẠO DỮ LIỆU MẶC ĐỊNH
-- =====================================================

-- Thêm các loại game
INSERT INTO game_types (game_name, game_description, game_code) VALUES
('Ghép từ', 'Ghép từ tiếng Anh với nghĩa tiếng Việt', 'word_match'),
('Ghép câu', 'Ghép các phần của câu để tạo câu hoàn chỉnh', 'sentence_match'),
('Ghép tranh', 'Ghép từ với hình ảnh tương ứng', 'picture_match');

-- =====================================================
-- VIEWS HỮU ÍCH
-- =====================================================

-- View thống kê người dùng
CREATE VIEW user_statistics AS
SELECT
    u.user_id,
    u.username,
    u.full_name,
    u.english_level,
    COUNT(DISTINCT lp.lesson_id) as lessons_completed,
    COUNT(DISTINCT tr.test_id) as tests_taken,
    AVG(tr.score) as average_test_score,
    COUNT(DISTINCT se.exercise_id) as exercises_submitted,
    AVG(se.score) as average_exercise_score,
    COUNT(DISTINCT gs.game_id) as games_played
FROM users u
LEFT JOIN learning_progress lp ON u.user_id = lp.user_id AND lp.is_completed = TRUE
LEFT JOIN test_results tr ON u.user_id = tr.user_id AND tr.status = 'completed'
LEFT JOIN student_exercises se ON u.user_id = se.user_id
LEFT JOIN game_scores gs ON u.user_id = gs.user_id
GROUP BY u.user_id, u.username, u.full_name, u.english_level;

-- View danh sách bài học theo level
CREATE VIEW lessons_by_level AS
SELECT
    t.topic_name,
    l.lesson_id,
    l.lesson_title,
    l.lesson_level,
    l.lesson_order,
    COUNT(DISTINCT v.vocab_id) as vocab_count,
    COUNT(DISTINCT e.exercise_id) as exercise_count,
    COUNT(DISTINCT ts.test_id) as test_count
FROM lessons l
JOIN topics t ON l.topic_id = t.topic_id
LEFT JOIN vocabulary v ON l.lesson_id = v.lesson_id
LEFT JOIN exercises e ON l.lesson_id = e.lesson_id
LEFT JOIN tests ts ON l.lesson_id = ts.lesson_id
WHERE l.is_active = TRUE
GROUP BY t.topic_name, l.lesson_id, l.lesson_title, l.lesson_level, l.lesson_order
ORDER BY l.lesson_level, l.lesson_order;
