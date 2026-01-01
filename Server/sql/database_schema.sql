-- Thiết lập hệ thống
SET NAMES 'utf8mb4';

-- 1. Xóa database nếu đã tồn tại và tạo mới
DROP DATABASE IF EXISTS english_learning_system;
CREATE DATABASE english_learning_system CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
USE english_learning_system;

-- 2. Bảng Lesson (Bài học chính)
CREATE TABLE Lesson (
    id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(255) NOT NULL,
    level VARCHAR(50)
) ENGINE=InnoDB;

-- 3. Bảng SubLesson (Bài học chi tiết)
CREATE TABLE SubLesson (
    id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(255) NOT NULL,
    audio VARCHAR(255),
    word VARCHAR(500),
    grammar VARCHAR(500),
    passage TEXT,
    lessonId INT,
    CONSTRAINT fk_sublesson_lesson FOREIGN KEY (lessonId) 
        REFERENCES Lesson(id) ON DELETE CASCADE
) ENGINE=InnoDB;

-- 4. Bảng Test (Bài kiểm tra)
CREATE TABLE Test (
    id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(255) NOT NULL,
    lessonId INT,
    CONSTRAINT fk_test_lesson FOREIGN KEY (lessonId) 
        REFERENCES Lesson(id) ON DELETE CASCADE
) ENGINE=InnoDB;

-- 5. Bảng TestContent (Câu hỏi trắc nghiệm)
CREATE TABLE TestContent (
    id INT AUTO_INCREMENT PRIMARY KEY,
    testid INT,
    question TEXT NOT NULL,
    ans1 TEXT,
    ans2 TEXT,
    ans3 TEXT,
    ans4 TEXT,
    correctans VARCHAR(255),
    CONSTRAINT fk_content_test FOREIGN KEY (testid) 
        REFERENCES Test(id) ON DELETE CASCADE
) ENGINE=InnoDB;

-- 6. Bảng Người dùng (Lưu thông tin tài khoản)
CREATE TABLE NguoiDung (
    id INT AUTO_INCREMENT PRIMARY KEY,
    username VARCHAR(100) NOT NULL UNIQUE,
    email VARCHAR(150) NOT NULL UNIQUE,
    password VARCHAR(255) NOT NULL,
    level VARCHAR(50),
    role VARCHAR(50) DEFAULT 'user'
) ENGINE=InnoDB;

-- 7. Bảng Tin nhắn (Hỗ trợ trực tuyến)
CREATE TABLE TinNhan (
    id INT AUTO_INCREMENT PRIMARY KEY,
    senderid INT,
    content TEXT,
    time DATETIME DEFAULT CURRENT_TIMESTAMP,
    CONSTRAINT fk_message_user FOREIGN KEY (senderid) 
        REFERENCES NguoiDung(id) ON DELETE CASCADE
) ENGINE=InnoDB;

-- 8. Bảng Exercise (Bài tập tự luận)
CREATE TABLE Exercise (
    id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(255) NOT NULL,
    writingquestion TEXT NOT NULL,
    essayLength INT,
    level VARCHAR(50)
) ENGINE=InnoDB;

-- 9. Bảng ExerciseProgress (Tiến độ bài tập tự luận)
CREATE TABLE ExerciseProgress (
    id INT AUTO_INCREMENT PRIMARY KEY,
    exerciseId INT,
    userId INT,
    content TEXT,
    mark FLOAT,
    CONSTRAINT fk_ex_prog_exercise FOREIGN KEY (exerciseId) REFERENCES Exercise(id) ON DELETE CASCADE,
    CONSTRAINT fk_ex_prog_user FOREIGN KEY (userId) REFERENCES NguoiDung(id) ON DELETE CASCADE
) ENGINE=InnoDB;

-- 10. Bảng TestProgress (Chỉ thay đổi testId và khóa chính hỗn hợp)
CREATE TABLE TestProgress (
    testId INT,
    userId INT,
    PRIMARY KEY (testId, userId),
    CONSTRAINT fk_test_prog_test FOREIGN KEY (testId) REFERENCES Test(id) ON DELETE CASCADE,
    CONSTRAINT fk_test_prog_user FOREIGN KEY (userId) REFERENCES NguoiDung(id) ON DELETE CASCADE
) ENGINE=InnoDB;

-- 11. Bảng SubLessonProgress (Tiến độ bài học chi tiết)
CREATE TABLE SubLessonProgress (
    id INT AUTO_INCREMENT PRIMARY KEY,
    userId INT,
    subLessonId INT,
    CONSTRAINT fk_sub_prog_user FOREIGN KEY (userId) REFERENCES NguoiDung(id) ON DELETE CASCADE,
    CONSTRAINT fk_sub_prog_lesson FOREIGN KEY (subLessonId) REFERENCES SubLesson(id) ON DELETE CASCADE
) ENGINE=InnoDB;

-- 12. Bảng VocabularyMatch (Ghép từ vựng)
CREATE TABLE VocabularyMatch (
    id INT AUTO_INCREMENT PRIMARY KEY,
    word VARCHAR(255) NOT NULL,
    definition TEXT NOT NULL
) ENGINE=InnoDB;

-- 13. Bảng GrammarRace (Đua xe ngữ pháp)
CREATE TABLE GrammarRace (
    id INT AUTO_INCREMENT PRIMARY KEY,
    text TEXT NOT NULL,
    opt1 TEXT,
    opt2 TEXT,
    opt3 TEXT,
    ans VARCHAR(255)
) ENGINE=InnoDB;

-- 14. Bảng WordScramble (Sắp xếp từ)
CREATE TABLE WordScramble (
    id INT AUTO_INCREMENT PRIMARY KEY,
    word VARCHAR(255) NOT NULL,
    hint TEXT
) ENGINE=InnoDB;

-- 15. Bảng IdiomQuiz (Câu đố thành ngữ)
CREATE TABLE IdiomQuiz (
    id INT AUTO_INCREMENT PRIMARY KEY,
    idiom VARCHAR(255) NOT NULL,
    context TEXT,
    opt1 TEXT,
    opt2 TEXT,
    opt3 TEXT,
    opt4 TEXT,
    ans VARCHAR(255)
) ENGINE=InnoDB;

SELECT '--- DATABASE ĐÃ ĐƯỢC CẬP NHẬT VÀ KHỞI TẠO HOÀN TẤT ---' AS 'Kết quả';