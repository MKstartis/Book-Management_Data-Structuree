# 도서 관리 프로그램 (C · 이진 탐색 트리)

A console book-management program in C. Books are kept in a binary search tree ordered by title, so registering, listing and searching stay fast as the collection grows.

C 언어로 만든 콘솔 도서 관리 프로그램입니다. 책을 **이진 탐색 트리(Binary Search Tree)** 에 저장하고, 도서 등록 · 전체 조회 · 검색 · 정보 수정 · 대여/반납을 메뉴로 처리합니다. Visual Studio에서 빌드하는 Windows 콘솔 앱입니다.

## 기능

| 메뉴 | 함수 | 설명 |
| --- | --- | --- |
| `[1] 책 등록` | `addBook` | 제목을 키로 이진 탐색 트리에 재귀 삽입. 제목·지은이·출판사·고유번호를 입력받고, 같은 제목이 이미 있으면 중복 등록을 거부 |
| `[2] 전체 조회` | `searchAll` | 중위 순회(in-order)로 트리를 돌며 책 제목 오름차순으로 전체 목록 출력 (번호, 고유번호, 제목, 지은이, 출판사) |
| `[3] 책 검색` | `searchBook` | 제목 / 지은이 / 출판사 중 기준을 골라 검색하고, 찾은 책의 제목·지은이·고유번호·대여 가능 여부를 출력 |
| `[4] 책 정보 수정` | `modifyBook` | 제목 / 지은이 / 출판사 중 항목을 골라 값 변경 |
| `[5] 책 삭제` | `deleteBook` | 함수 자리만 잡혀 있고 구현은 비어 있음 (아래 제한 참고) |
| `[6] 도서 반납 및 대여` | `rent_returnBook` | 책을 찾은 뒤 `대여` 또는 `반납`을 선택. y/n 확인을 거쳐 `BookRent` 값을 0(대여 중) / 1(대여 가능)으로 토글 |
| `[0] 종료` | `main` | 프로그램 종료 |

## 자료 구조

`구조체.h`에 정의된 연결 리스트형 이진 탐색 트리 노드입니다.

```c
typedef struct Book {
    char BookName[50];     // 책 제목 (트리의 정렬 키)
    char BookAuthor[50];   // 지은이
    char publisher[50];    // 출판사
    int  BookRent;         // 대여 가능 여부 (1: 대여 가능, 0: 대여 중)
    int  BookNum;          // 책 고유번호
    struct Book* left;     // 왼쪽 자식 (제목이 작은 책)
    struct Book* right;    // 오른쪽 자식 (제목이 큰 책)
} Book;
```

- 삽입과 탐색 모두 `strcmp` 결과로 왼쪽/오른쪽 자식을 정하는 표준 BST 규칙을 따릅니다.
- 노드는 `malloc`으로 할당하며, 등록 시 `BookRent = 1`(대여 가능)로 초기화합니다.

## 파일 구조

```
Book-Management_Data-Structuree/
├── 자료구조조.sln                    # Visual Studio 2022 솔루션
├── 자료구조조/
│   ├── main.c                        # 메뉴 루프와 모든 기능 함수
│   ├── 구조체.h                       # Book 구조체와 상수 정의 (BOOK_NAME / BOOK_AUTHOR / BOOK_PUBLISHER = 50)
│   ├── 자료구조조.vcxproj             # 프로젝트 설정 (v143, Windows SDK 10.0)
│   ├── 자료구조조.vcxproj.filters
│   └── 자료구조조.vcxproj.user
├── README.md
└── .gitignore                        # Visual Studio 빌드 산출물 제외
```

## 빌드 및 실행

1. Visual Studio 2022에서 `자료구조조.sln`을 엽니다.
2. 구성은 `Debug`/`Release` × `x64`/`x86` 중 하나를 고릅니다 (프로젝트 도구 집합 `v143`, Windows SDK 10.0).
3. `Ctrl+F5`로 빌드 후 실행하면 콘솔 메뉴가 뜹니다.

> 소스 파일이 **CP949(EUC-KR)로 저장**되어 있습니다. Visual Studio에서 한글이 깨져 보이면 파일을 CP949로 열거나, UTF-8로 다시 저장한 뒤 빌드하세요.
> `windows.h`, `gets`, `scanf_s`, `strcpy_s`를 사용하는 MSVC 전용 코드라 gcc/Linux 환경에서는 그대로 컴파일되지 않습니다.

## 구현 메모 / 제한

- **책 삭제(`deleteBook`)는 미구현**입니다. 함수 본문이 비어 있고, `main`의 `case 5`도 주석 처리되어 있어 메뉴 5번을 눌러도 동작하지 않습니다.
- 검색은 제목 기준일 때 BST 순서를 그대로 따라가지만, 지은이·출판사 기준 검색은 같은 트리 경로를 따라가며 비교하므로 정확한 전체 검색이 아닙니다.
- 입력은 `gets`/`scanf_s`를 사용하는 콘솔 방식이며, 파일 저장이나 DB 연동 없이 메모리에만 유지됩니다(프로그램 종료 시 소멸).
- 발표 자료와 설명 문서: [PPT (미리캔버스)](https://www.miricanvas.com/v/1245xv2) · [설명 문서 (Google Drive)](https://drive.google.com/file/d/1bnvh3NewDIhG6e7RF6WQPvrcFiBButdm/view?usp=sharing)
