-- 1. Thiết lập kết nối sử dụng bảng mã UTF-8
SET NAMES 'utf8mb4';
USE english_learning_system;

-- 2. Đảm bảo bảng mã đồng nhất cho các bảng
ALTER TABLE NguoiDung CONVERT TO CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
ALTER TABLE Lesson CONVERT TO CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
ALTER TABLE SubLesson CONVERT TO CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
ALTER TABLE Test CONVERT TO CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
ALTER TABLE TestContent CONVERT TO CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
ALTER TABLE TinNhan CONVERT TO CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
ALTER TABLE Exercise CONVERT TO CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
ALTER TABLE ExerciseProgress CONVERT TO CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
ALTER TABLE TestProgress CONVERT TO CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
ALTER TABLE SubLessonProgress CONVERT TO CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;

SELECT '--- BẮT ĐẦU CHÈN TOÀN BỘ DỮ LIỆU MẪU ĐẦY ĐỦ ---' AS 'Tiến trình';

-- ---------------------------------------------------------
-- 1. DỮ LIỆU BẢNG NguoiDung
-- ---------------------------------------------------------
INSERT INTO NguoiDung (username, email, password, level, role) VALUES 
('gv_thanh', 'thanh.teacher@example.com', 'hash_pass_123', 'Cao cấp', 'teacher'),
('gv_lan', 'lan.english@example.com', 'hash_pass_456', 'Trung cấp', 'teacher'),
('hocsinh_an', 'an.nguyen@example.com', 'pass_an_1', 'Sơ cấp', 'user'),
('hocsinh_binh', 'binh.le@example.com', 'pass_binh_2', 'Trung cấp', 'user'),
('hocsinh_chi', 'chi.dang@example.com', 'pass_chi_3', 'Cao cấp', 'user');

-- ---------------------------------------------------------
-- 2. DỮ LIỆU BẢNG Lesson
-- ---------------------------------------------------------
INSERT INTO Lesson (name, level) VALUES 
('Làm quen với bảng chữ cái', 'Sơ cấp'),
('Giao tiếp tại nhà hàng', 'Trung cấp'),
('Phân tích cấu trúc câu phức', 'Cao cấp'),
('Thì hiện tại đơn', 'Sơ cấp'),
('Thuyết trình bằng tiếng Anh', 'Cao cấp');

-- ---------------------------------------------------------
-- 3. DỮ LIỆU BẢNG SubLesson (Sử dụng link video demo trực tiếp .mp4)
-- ---------------------------------------------------------
INSERT INTO SubLesson (name, audio, word, grammar, passage, lessonId) VALUES 
('Nguyên âm và phụ âm', 'https://www.w3schools.com/html/mov_bbb.mp4', 'https://www.w3.org/WAI/ER/tests/xhtml/testfiles/resources/pdf/dummy.pdf', 'https://learnenglish.britishcouncil.org/grammar/a1-a2-grammar', 'Hôm nay chúng ta sẽ học cách phát âm các nguyên âm cơ bản trong tiếng Anh.', 1),
('Cách đặt món ăn', 'https://vjs.zencdn.net/v/oceans.mp4', 'https://prospect.org/downloads/4014/download/Dummy_PDF.pdf', 'https://www.englishgrammar.org/lessons/', 'Khi vào nhà hàng, bạn cần biết cách yêu cầu thực đơn và gọi món.', 2),
('Mệnh đề quan hệ', 'http://techslides.com/demos/sample-videos/small.mp4', 'https://www.clickdimensions.com/links/TestPDFfile.pdf', 'https://dictionary.cambridge.org/grammar/british-grammar/relative-clauses', 'Bài học này đi sâu vào việc nối các câu đơn thành câu phức.', 3),
('Động từ To Be', 'https://media.w3.org/2010/05/sintel/trailer.mp4', 'https://www.unm.edu/~unmvclib/forrest/test.pdf', 'https://www.perfect-english-grammar.com/present-simple.html', 'Cách sử dụng Am/Is/Are trong đời sống hằng ngày.', 4),
('Cấu trúc bài thuyết trình', 'https://media.w3.org/2010/05/video/movie_300.mp4', 'https://academic.oup.com/DocumentLibrary/Common/Permissions/Standard_Licence.pdf', 'https://prowritingaid.com/grammar-guide', 'Kỹ năng mở đầu và kết thúc một buổi thuyết trình chuyên nghiệp.', 5);

-- ---------------------------------------------------------
-- 4. DỮ LIỆU BẢNG Test
-- ---------------------------------------------------------
INSERT INTO Test (name, lessonId) VALUES 
('Kiểm tra Bảng chữ cái', 1),
('Kiểm tra Giao tiếp nhà hàng', 2),
('Kiểm tra Ngữ pháp nâng cao', 3),
('Kiểm tra Thì hiện tại', 4);

-- ---------------------------------------------------------
-- 5. DỮ LIỆU BẢNG TestContent
-- ---------------------------------------------------------
INSERT INTO TestContent (testid, question, ans1, ans2, ans3, ans4, correctans) VALUES 
(1, 'Chữ cái nào sau đây là nguyên âm?', 'B', 'C', 'A', 'D', 'A'),
(1, 'Cách phát âm chữ "E" trong từ "Bed"?', '/i:/', '/e/', '/æ/', '/a:/', '/e/'),
(2, 'Khi muốn thanh toán, bạn nói gì?', 'Hello', 'The bill, please', 'Goodbye', 'I am hungry', 'The bill, please'),
(3, 'Chọn đại từ quan hệ phù hợp: The man ___ lives next door is a doctor.', 'Which', 'Whom', 'Who', 'Whose', 'Who'),
(4, 'I ___ a student.', 'am', 'is', 'are', 'be', 'am');

-- ---------------------------------------------------------
-- 6. DỮ LIỆU BẢNG TinNhan
-- ---------------------------------------------------------
INSERT INTO TinNhan (senderid, content, time) VALUES 
(1, 'Chào cả lớp, hôm nay các em có câu hỏi nào về bài tập không?', '2023-10-27 08:00:00'),
(3, 'Thưa thầy, em vẫn chưa hiểu cách dùng mạo từ A/An.', '2023-10-27 08:05:00'),
(1, 'Em xem lại link ngữ pháp trong bài 4 nhé, rất chi tiết đấy.', '2023-10-27 08:10:00'),
(4, 'Bài thi ở mức Trung cấp khá khó, em cần thêm tài liệu ạ.', '2023-10-27 09:15:00'),
(2, 'Cô đã cập nhật thêm tài liệu vào mục SubLesson rồi nhé Bình.', '2023-10-27 09:20:00');

-- ---------------------------------------------------------
-- 7. DỮ LIỆU BẢNG Exercise
-- ---------------------------------------------------------
INSERT INTO Exercise (name, writingquestion, essayLength, level) VALUES 
('Miêu tả bản thân', 'Hãy viết một đoạn văn ngắn giới thiệu về tên, tuổi và sở thích của bạn.', 100, 'Sơ cấp'),
('Kể về một kỳ nghỉ', 'Viết về chuyến du lịch đáng nhớ nhất của bạn cùng gia đình.', 250, 'Trung cấp'),
('Quan điểm về AI', 'Trình bày suy nghĩ của bạn về tác động của trí tuệ nhân tạo đối với giáo dục hiện đại.', 500, 'Cao cấp');

-- ---------------------------------------------------------
-- 8. DỮ LIỆU BẢNG SubLessonProgress
-- ---------------------------------------------------------
INSERT INTO SubLessonProgress (userId, subLessonId) VALUES 
(3, 1), (3, 4), 
(4, 2);

-- ---------------------------------------------------------
-- 9. DỮ LIỆU BẢNG TestProgress (CẬP NHẬT: testId + userId)
-- ---------------------------------------------------------
INSERT INTO TestProgress (testId, userId) VALUES 
(1, 3), 
(4, 4);

-- ---------------------------------------------------------
-- 10. DỮ LIỆU BẢNG ExerciseProgress
-- ---------------------------------------------------------
INSERT INTO ExerciseProgress (exerciseId, userId, content, mark) VALUES 
(1, 3, 'My name is An. I am a student and I love English.', 8.5),
(2, 4, 'Last summer, my family went to the beach. It was a great vacation.', 7.0);

-- ---------------------------------------------------------
-- 11. DỮ LIỆU BẢNG VocabularyMatch (5 bản ghi)
-- ---------------------------------------------------------
INSERT INTO VocabularyMatch (word, definition) VALUES 
('Diligent', 'Chăm chỉ, siêng năng'),
('Ambitious', 'Có nhiều hoài bão, khát vọng'),
('Compassionate', 'Lòng trắc ẩn, nhân ái'),
('Persistent', 'Kiên trì, bền bỉ'),
('Optimistic', 'Lạc quan, yêu đời');

-- ---------------------------------------------------------
-- 12. DỮ LIỆU BẢNG GrammarRace (5 bản ghi)
-- ---------------------------------------------------------
INSERT INTO GrammarRace (text, opt1, opt2, opt3, ans) VALUES 
('She ___ to the gym every day.', 'go', 'goes', 'going', 'goes'),
('If I ___ you, I would take that offer.', 'am', 'was', 'were', 'were'),
('They have been playing football ___ 2 hours.', 'for', 'since', 'during', 'for'),
('By the time you arrive, we ___ dinner.', 'will finish', 'finished', 'will have finished', 'will have finished'),
('I don''t mind ___ for a few more minutes.', 'to wait', 'waiting', 'wait', 'waiting');

-- ---------------------------------------------------------
-- 13. DỮ LIỆU BẢNG WordScramble (5 bản ghi)
-- ---------------------------------------------------------
INSERT INTO WordScramble (word, hint) VALUES 
('Hello', 'Lời chào cơ bản, độ dài 5 chữ cái'),
('English', 'Ngôn ngữ bạn đang học, bắt đầu bằng chữ E'),
('Library', 'Nơi chứa rất nhiều sách để mượn và đọc'),
('Success', 'Trạng thái đạt được mục tiêu mong muốn'),
('Climate', 'Thời tiết trung bình của một vùng trong thời gian dài');

-- ---------------------------------------------------------
-- 14. DỮ LIỆU BẢNG IdiomQuiz (5 bản ghi)
-- ---------------------------------------------------------
INSERT INTO IdiomQuiz (idiom, context, opt1, opt2, opt3, opt4, ans) VALUES 
('Bite the bullet', 'Despite the pain, he had to...', 'Đấu tranh cho những gì mình tin', 'Cắn một viên thuốc giảm đau', 'Chấp nhận một tình huống khó khăn/khó chịu', 'Buông xuôi mọi việc', 'Chấp nhận một tình huống khó khăn/khó chịu'),
('Break a leg', 'You have an audition tomorrow? ___!', 'Hãy cẩn thận kẻo ngã', 'Chúc may mắn (thường dùng trong nghệ thuật)', 'Đừng bỏ cuộc', 'Làm tốt lắm', 'Chúc may mắn (thường dùng trong nghệ thuật)'),
('Under the weather', 'I cannot go to work today because I am feeling ___', 'Rất hào hứng', 'Hơi mệt hoặc bị ốm', 'Rất giàu có', 'Đang gặp nguy hiểm', 'Hơi mệt hoặc bị ốm'),
('Piece of cake', 'Don''t worry about the test, it''s a ___', 'Một việc rất dễ dàng', 'Một việc rất khó khăn', 'Một món quà bất ngờ', 'Một miếng bánh ngọt', 'Một việc rất dễ dàng'),
('Call it a day', 'We have been working for 10 hours. Let''s ___', 'Tiếp tục làm việc', 'Bắt đầu một ngày mới', 'Dừng làm việc và đi về', 'Nghỉ giải lao 5 phút', 'Dừng làm việc và đi về');

SELECT '--- HOÀN TẤT NẠP TOÀN BỘ DỮ LIỆU MẪU ---' AS 'Kết quả';