-- =====================================================
-- DỮ LIỆU MẪU CHO HỆ THỐNG HỌC TIẾNG ANH
-- =====================================================

USE english_learning_system;

-- =====================================================
-- NGƯỜI DÙNG MẪU
-- =====================================================

-- Mật khẩu: "123456" (đơn giản để test)
INSERT INTO users (username, password_hash, email, full_name, role, english_level) VALUES
('admin', '123456', 'admin@test.com', 'Admin System', 'admin', 'advanced'),
('teacher1', '123456', 'teacher1@test.com', 'Nguyen Van Giao', 'teacher', 'advanced'),
('student1', '123456', 'student1@test.com', 'Tran Thi Hoc', 'student', 'beginner'),
('student2', '123456', 'student2@test.com', 'Le Van Minh', 'student', 'intermediate'),
('student3', '123456', 'student3@test.com', 'Pham Thi Lan', 'student', 'advanced');

-- =====================================================
-- CHỦ ĐỀ VÀ BÀI HỌC
-- =====================================================

INSERT INTO topics (topic_name, description) VALUES
('Greetings', 'Chao hoi va gioi thieu'),
('Daily Activities', 'Hoat dong hang ngay'),
('Food & Dining', 'Do an va an uong'),
('Travel', 'Du lich'),
('Work & Business', 'Cong viec'),
('Health', 'Suc khoe');

-- Bài học Beginner
INSERT INTO lessons (topic_id, lesson_title, lesson_level, lesson_order, video_url, audio_url, reading_text, vocabulary_content, grammar_content) VALUES
(1, 'Hello! Nice to meet you', 'beginner', 1,
 'http://example.com/video/lesson1.mp4',
 'http://example.com/audio/lesson1.mp3',
 'A: Hello! My name is John.\nB: Hi! I am Mary. Nice to meet you.',
 'hello, hi, name, meet, nice',
 'Present Simple Tense'),

(2, 'My Daily Routine', 'beginner', 1,
 'http://example.com/video/lesson2.mp4',
 'http://example.com/audio/lesson2.mp3',
 'I wake up at 6 AM. I brush my teeth and have breakfast.',
 'wake up, brush, breakfast, lunch, dinner',
 'Present Simple'),

(3, 'At the Restaurant', 'beginner', 1,
 'http://example.com/video/lesson3.mp4',
 'http://example.com/audio/lesson3.mp3',
 'Waiter: What would you like?\nCustomer: I would like a pizza.',
 'restaurant, menu, order, food, drink',
 'Would like to');

-- Bài học Intermediate
INSERT INTO lessons (topic_id, lesson_title, lesson_level, lesson_order, video_url, audio_url, reading_text, vocabulary_content, grammar_content) VALUES
(4, 'Planning a Trip', 'intermediate', 1,
 'http://example.com/video/lesson4.mp4',
 'http://example.com/audio/lesson4.mp3',
 'You should book your flights early. Compare prices online.',
 'trip, flight, booking, hotel, destination',
 'Should/Ought to'),

(5, 'Job Interview', 'intermediate', 1,
 'http://example.com/video/lesson5.mp4',
 'http://example.com/audio/lesson5.mp3',
 'Dress professionally and arrive on time.',
 'interview, resume, experience, salary',
 'Present Perfect');

-- Bài học Advanced
INSERT INTO lessons (topic_id, lesson_title, lesson_level, lesson_order, video_url, audio_url, reading_text, vocabulary_content, grammar_content) VALUES
(6, 'Mental Health', 'advanced', 1,
 'http://example.com/video/lesson6.mp4',
 'http://example.com/audio/lesson6.mp3',
 'Mental health is as important as physical health.',
 'wellness, mindfulness, therapy, meditation',
 'Passive voice');

-- =====================================================
-- TỪ VỰNG
-- =====================================================

INSERT INTO vocabulary (lesson_id, word, pronunciation, meaning, example_sentence) VALUES
(1, 'Hello', 'he-lou', 'Xin chao', 'Hello, how are you?'),
(1, 'Nice', 'nais', 'Tot, de chiu', 'Nice to meet you.'),
(2, 'Wake up', 'weik ap', 'Thuc day', 'I wake up at 6 AM.'),
(2, 'Breakfast', 'brek-fast', 'Bua sang', 'I eat breakfast at 7 AM.'),
(3, 'Restaurant', 'res-to-rant', 'Nha hang', 'We went to a restaurant.'),
(3, 'Menu', 'men-yu', 'Thuc don', 'Can I see the menu?');

-- =====================================================
-- BÀI KIỂM TRA
-- =====================================================

INSERT INTO tests (lesson_id, test_title, test_type, duration_minutes, passing_score) VALUES
(1, 'Greetings Quiz', 'quiz', 15, 70.00),
(2, 'Daily Routine Test', 'mixed', 20, 75.00),
(3, 'Restaurant Test', 'fill_blank', 15, 70.00);

-- Câu hỏi test 1
INSERT INTO test_questions (test_id, question_type, question_text, question_order, option_a, option_b, option_c, option_d, correct_answer, points) VALUES
(1, 'multiple_choice', 'How do you greet someone?', 1, 'Good night', 'Good morning', 'Goodbye', 'Thank you', 'B', 1.00),
(1, 'multiple_choice', 'Response to Nice to meet you?', 2, 'See you', 'Nice to meet you too', 'Good luck', 'Thanks', 'B', 1.00),
(1, 'fill_blank', 'My _____ is John.', 3, NULL, NULL, NULL, NULL, 'name', 1.00);

-- Câu hỏi test 2
INSERT INTO test_questions (test_id, question_type, question_text, question_order, option_a, option_b, option_c, option_d, correct_answer, points) VALUES
(2, 'multiple_choice', 'I _____ at 6 AM.', 1, 'wake up', 'waking up', 'woke up', 'wakes', 'A', 1.00),
(2, 'arrange_sentence', 'Arrange: up / I / 6 AM / wake / at', 2, NULL, NULL, NULL, NULL, 'I wake up at 6 AM', 1.00);

-- =====================================================
-- BÀI TẬP
-- =====================================================

INSERT INTO exercises (lesson_id, exercise_title, exercise_type, instruction) VALUES
(1, 'Introduce Yourself', 'write_paragraph', 'Write about yourself: name, age, city'),
(2, 'Describe Your Day', 'write_paragraph', 'What do you do every day?'),
(1, 'Greeting Talk', 'speaking', 'Record yourself greeting someone');

-- =====================================================
-- TRÒ CHƠI
-- =====================================================

INSERT INTO games (game_type_id, lesson_id, game_title, difficulty_level, created_by) VALUES
(1, 1, 'Greetings Match', 'beginner', 1),
(2, 2, 'Daily Routine Match', 'beginner', 1),
(3, 3, 'Food Picture Match', 'beginner', 1);

-- Game 1: Ghép từ
INSERT INTO word_match_items (game_id, word_english, word_vietnamese) VALUES
(1, 'Hello', 'Xin chao'),
(1, 'Goodbye', 'Tam biet'),
(1, 'Thank you', 'Cam on'),
(1, 'Please', 'Lam on'),
(1, 'Sorry', 'Xin loi');

-- Game 2: Ghép câu
INSERT INTO sentence_match_items (game_id, sentence_part1, sentence_part2) VALUES
(2, 'I wake up', 'at 6 AM'),
(2, 'I brush', 'my teeth'),
(2, 'I go to', 'school'),
(2, 'I have lunch', 'at 12 PM'),
(2, 'I go to bed', 'at 10 PM');

-- Game 3: Ghép tranh
INSERT INTO picture_match_items (game_id, word, image_url) VALUES
(3, 'Pizza', 'http://example.com/img/pizza.jpg'),
(3, 'Burger', 'http://example.com/img/burger.jpg'),
(3, 'Rice', 'http://example.com/img/rice.jpg'),
(3, 'Salad', 'http://example.com/img/salad.jpg'),
(3, 'Coffee', 'http://example.com/img/coffee.jpg');

-- =====================================================
-- PHÒNG CHAT
-- =====================================================

INSERT INTO chat_rooms (room_name, room_type) VALUES
('General', 'group'),
('Student1-Teacher1', 'teacher_student'),
('Student2-Student3', 'private');

INSERT INTO chat_room_members (room_id, user_id) VALUES
(1, 3), (1, 4), (1, 5),
(2, 3), (2, 2),
(3, 4), (3, 5);

INSERT INTO messages (room_id, sender_id, message_content) VALUES
(1, 3, 'Hello everyone!'),
(1, 4, 'Welcome!'),
(2, 3, 'Can you help me?'),
(2, 2, 'Of course!');

-- =====================================================
-- KẾT QUẢ HỌC TẬP
-- =====================================================

INSERT INTO test_results (user_id, test_id, score, total_questions, correct_answers, status) VALUES
(3, 1, 85.00, 3, 3, 'completed'),
(4, 1, 92.00, 3, 3, 'completed');

INSERT INTO student_exercises (user_id, exercise_id, submission_content, score, teacher_comment, graded_by) VALUES
(3, 1, 'My name is Hoc. I am 20 years old. I live in Hanoi.', 9.0, 'Good job!', 2);

INSERT INTO game_scores (user_id, game_id, score, time_taken_seconds) VALUES
(3, 1, 100, 45),
(4, 1, 95, 52),
(5, 1, 100, 38);

INSERT INTO learning_progress (user_id, lesson_id, completion_percentage, is_completed) VALUES
(3, 1, 100.00, TRUE),
(3, 2, 75.00, FALSE),
(4, 1, 100.00, TRUE);

-- =====================================================
-- LOG
-- =====================================================

INSERT INTO server_logs (log_type, user_id, ip_address, request_command, response_code, response_message) VALUES
('request', 3, '127.0.0.1', 'LOGIN', 200, 'Login success'),
('request', 4, '127.0.0.1', 'GET_LESSONS', 200, 'Get lessons success');
