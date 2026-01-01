- Khởi tạo database :
  Bước 1 :
  cmd /c "mysql -u root -p < database_schema.sql"
  Bước 2 :
  cmd /c "mysql -u root -p < sample_data.sql"

- Khởi tạo chương trình :
  make clean
  make
