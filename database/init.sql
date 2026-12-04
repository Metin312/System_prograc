CREATE TABLE stu(
    id SERIAL PRIMARY KEY,
    Stu_name varchar(550)  NOT NULL,
    Stu_surname varchar(550)  NOT NULL,
    Stu_number varchar(550) UNIQUE NOT NULL,
    Stu_email varchar(550) UNIQUE NOT NULL);
