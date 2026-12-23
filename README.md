# 도서 관리 프로그램 (C, 이진 탐색 트리)

콘솔로 책을 등록하고 찾아보는 도서 관리 프로그램입니다. 책을 이진 탐색 트리(BST)에 제목순으로 저장하고 등록, 전체 조회, 검색, 정보 수정, 삭제, 대여와 반납을 메뉴로 처리합니다. 원래 Visual Studio 과제로 만들었던 코드인데, 2026-12-23에 표준 C로 정리하면서 gcc로도 빌드하고 테스트할 수 있게 바꿨습니다.

## 메뉴

| 메뉴 | 함수 | 설명 |
| --- | --- | --- |
| `[1] 책 등록` | `addBook` | 제목을 키로 이진 탐색 트리에 삽입. 제목, 지은이, 출판사, 고유번호를 입력받고 같은 제목이나 같은 고유번호면 거부 |
| `[2] 전체 조회` | `searchAll` | 중위 순회(in-order)로 제목 오름차순 출력. 번호는 조회할 때마다 1번부터 다시 셈 |
| `[3] 책 검색` | `searchBook` | 제목, 지은이, 출판사 중 기준을 골라 검색. 제목은 BST 탐색, 지은이와 출판사는 트리 전체를 훑어 처음 찾은 책 반환 |
| `[4] 책 정보 수정` | `modifyBook` | 책을 찾은 뒤 제목, 지은이, 출판사 중 하나를 변경. 제목은 정렬 기준이라 트리에서 뺐다가 새 제목으로 다시 넣음 |
| `[5] 책 삭제` | `deleteBook` | 제목으로 찾아 BST 삭제. 자식이 둘이면 오른쪽 서브트리의 가장 작은 노드를 끌어올림 |
| `[6] 도서 반납 및 대여` | `rent_returnBook` | 책을 찾아 대여(1에서 0)나 반납(0에서 1)을 y/n 확인 뒤 처리 |
| `[0] 종료` | `main` | 트리에 남은 노드를 모두 해제하고 종료 |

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

- 삽입과 제목 검색은 `strcmp` 결과로 왼쪽과 오른쪽 자식을 정하는 표준 BST 규칙을 따릅니다.
- 노드는 `malloc`으로 할당하고, 새로 등록한 책은 `BookRent = 1`(대여 가능)로 시작합니다.
- 지은이와 출판사 검색은 BST 순서로 좁힐 수 없어서 트리 전체를 검사합니다.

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
├── tests/
│   └── run_tests.sh                  # gcc로 빌드하고 입력을 넣어 메뉴 기능을 확인하는 테스트
├── README.md
└── .gitignore                        # Visual Studio 빌드 산출물 제외
```

## 빌드 및 실행

### Visual Studio 2022

1. `자료구조조.sln`을 엽니다.
2. 구성은 `Debug`/`Release` 와 `x64`/`x86` 중 하나를 고릅니다 (프로젝트 도구 집합 `v143`, Windows SDK 10.0).
3. `Ctrl+F5`로 빌드 후 실행하면 콘솔 메뉴가 뜹니다.

### gcc (Linux, macOS, MinGW)

```sh
gcc -std=c11 -Wall -Wextra -o book '자료구조조/main.c'
./book
```

소스는 UTF-8(BOM)로 저장되어 있어 Visual Studio와 gcc에서 한글이 그대로 보입니다. Windows가 아닌 환경에서는 `system("cls")`와 `system("pause")`를 호출하지 않고 그냥 넘어갑니다.

## 테스트

```sh
bash tests/run_tests.sh
```

등록, 중복 거부, 정렬 조회, 세 가지 검색, 수정(제목을 바꾼 뒤 정렬 유지 포함), 대여와 반납, 삭제(자식이 0개, 1개, 2개인 경우)를 입력을 흘려 넣어 확인합니다. 2026-12-23 기준 47개 항목이 통과했고, AddressSanitizer와 UndefinedBehaviorSanitizer를 켜고 돌려도 누수나 경고가 없었습니다.

## 2026-12-23 정리한 내용

- `gets`, `scanf_s`, `strcpy_s`, `rewind(stdin)`, `windows.h`에 기대던 입력과 화면 처리를 표준 C로 바꿨습니다. `fgets` 기반 도우미로 한 줄씩 받아서 버퍼 넘침을 막았습니다.
- `rent_returnBook`: void 함수에서 값을 `return`하던 컴파일 오류와, `case 1`에 `break`가 없어 `case 2`까지 흘러가던 문제를 고쳤습니다. 대여와 반납 뒤 한 번 더 할지 묻는 흐름을 정리하고 `0`(취소)을 넣었습니다.
- `modifyBook`: 끝나지 않던 무한 루프, 출판사를 지은이 칸에 쓰던 오류, 수정할 때마다 `addBook`으로 노드를 새로 넣던 문제를 고쳤습니다. 이제 책을 검색해 고르고 항목 하나를 바꾼 뒤 메뉴로 돌아갑니다. 제목을 바꾸면 정렬이 깨지지 않게 트리에서 빼서 다시 넣습니다.
- `searchBook`: 지은이와 출판사 검색이 BST 경로만 따라가던 문제를 고쳐 전체 트리를 탐색하게 했습니다. 찾지 못했을 때 입력 버퍼를 해제하지 않던 누수도 정리했습니다.
- 비어 있던 `deleteBook`을 구현하고 메뉴 `[5]`에 연결했습니다.
- `searchAll`: 조회할 때마다 번호가 이어서 늘어나던 문제를 고쳐 1번부터 다시 세게 했고, 빈 트리 안내를 넣었습니다.
- 종료할 때 `freeTree`로 남은 노드를 해제하고, 메모리 할당 실패 확인, 고유번호 중복 거부, 고유번호 1 이상 검증을 추가했습니다.
- 소스 인코딩을 CP949에서 UTF-8(BOM)으로 바꿔 GitHub에서도 한글이 깨지지 않게 했습니다.

## 구현 메모 / 제한

- 데이터는 메모리에만 있어서 프로그램을 끄면 사라집니다. 파일 저장이나 DB 연동은 없습니다.
- 지은이와 출판사로 검색하면 같은 값이 여러 책에 있어도 처음 찾은 책 하나만 돌려줍니다.
- 발표 자료와 설명 문서: [PPT (미리캔버스)](https://www.miricanvas.com/v/1245xv2), [설명 문서 (Google Drive)](https://drive.google.com/file/d/1bnvh3NewDIhG6e7RF6WQPvrcFiBButdm/view?usp=sharing)
