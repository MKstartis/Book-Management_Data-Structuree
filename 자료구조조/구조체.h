#pragma once
#define BOOK_NAME 50
#define BOOK_AUTHOR 50
#define BOOK_PUBLISHER 50

typedef struct Book {
    char BookName[BOOK_NAME]; // 책 제목 (트리 정렬 기준)
    char BookAuthor[BOOK_AUTHOR]; // 지은이
    char publisher[BOOK_PUBLISHER]; // 출판사
    int BookRent; // 대여 가능 여부 (1: 가능, 0: 대여 중)
    int BookNum; // 책 고유번호
    struct Book* left; // 왼쪽 자식
    struct Book* right; // 오른쪽 자식
} Book;
