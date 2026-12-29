#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "구조체.h"

#ifdef _WIN32
#include <windows.h>
#endif

int count = 0; // 전체 조회에서 책의 번호를 나타내기 위한 변수

/* ---------- 입력 도우미 ---------- */

/* 한 줄을 읽어 buf에 넣고 끝의 \n, \r을 뺀다. 입력이 끝나면 0을 반환 */
static int readLine(char* buf, size_t size) {
    size_t len;
    int c;

    if (size == 0) return 0;
    if (fgets(buf, (int)size, stdin) == NULL) {
        buf[0] = '\0';
        return 0;
    }
    len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    }
    else if (len == size - 1) {
        /* 한 줄이 버퍼보다 길면 남은 부분은 버린다 */
        while ((c = getchar()) != '\n' && c != EOF) { }
    }
    len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\r') buf[len - 1] = '\0';
    return 1;
}

/* 앞뒤 공백 제거 */
static void trimSpace(char* s) {
    size_t len = strlen(s);
    size_t start = 0;

    while (s[start] == ' ' || s[start] == '\t') start++;
    if (start > 0) memmove(s, s + start, len - start + 1);
    len = strlen(s);
    while (len > 0 && (s[len - 1] == ' ' || s[len - 1] == '\t')) {
        s[--len] = '\0';
    }
}

/* 정수 한 줄 입력. 성공하면 1, 아니면 0 (입력이 끝났는지는 feof로 확인) */
static int readInt(int* out) {
    char buf[64];
    char* end;
    long v;

    if (!readLine(buf, sizeof buf)) return 0;
    trimSpace(buf);
    if (buf[0] == '\0') return 0;
    v = strtol(buf, &end, 10);
    if (end == buf) return 0;
    while (*end == ' ' || *end == '\t') end++;
    if (*end != '\0') return 0;
    if (v < INT_MIN || v > INT_MAX) return 0;
    *out = (int)v;
    return 1;
}

/* 안내 문구를 출력하고 빈 값이 아닌 한 줄을 받는다. 입력이 끝나면 0 반환 */
static int askLine(const char* prompt, char* out, size_t size) {
    char line[256];

    for (;;) {
        printf("%s : \n", prompt);
        if (!readLine(line, sizeof line)) return 0;
        trimSpace(line);
        if (line[0] == '\0') {
            printf("빈 값은 입력할 수 없습니다.\n");
            continue;
        }
        if (strlen(line) >= size) {
            /* 잘라서 넣으면 한글 UTF-8 글자가 중간에서 끊기므로 다시 받는다 */
            printf("입력이 너무 깁니다. %d바이트 이내로 입력해주세요.\n", (int)(size - 1));
            continue;
        }
        snprintf(out, size, "%s", line);
        return 1;
    }
}

/* y/n 질문. y면 1, n이면 0, 그 밖의 입력이면 -1 */
static int askYesNo(const char* message) {
    char line[32];

    printf("%s (y/n)\n", message);
    if (!readLine(line, sizeof line)) return 0;
    trimSpace(line);
    if (line[0] == 'y' || line[0] == 'Y') return 1;
    if (line[0] == 'n' || line[0] == 'N') return 0;
    return -1;
}

/* Windows에서만 화면을 지우고 일시정지한다. 다른 환경에서는 그냥 넘어간다 */
static void clearScreen(void) {
#ifdef _WIN32
    system("cls");
#endif
}

static void pauseScreen(void) {
#ifdef _WIN32
    system("pause");
#endif
}

/* ---------- 트리 ---------- */

static Book* newBook(const char* name, const char* author, const char* publisher, int num, int rent) {
    Book* b = (Book*)malloc(sizeof(Book));
    if (b == NULL) return NULL;

    snprintf(b->BookName, BOOK_NAME, "%s", name);
    snprintf(b->BookAuthor, BOOK_AUTHOR, "%s", author);
    snprintf(b->publisher, BOOK_PUBLISHER, "%s", publisher);
    b->BookRent = rent;
    b->BookNum = num;
    b->left = NULL;
    b->right = NULL;
    return b;
}

static Book* insertNode(Book* root, Book* node) {
    int cmp;

    if (root == NULL) return node;
    cmp = strcmp(node->BookName, root->BookName);
    if (cmp < 0) root->left = insertNode(root->left, node);
    else if (cmp > 0) root->right = insertNode(root->right, node);
    else {
        printf("같은 책이 있습니다.\n");
        free(node);
    }
    return root;
}

Book* findByTitle(Book* root, const char* title) {
    int cmp;

    while (root != NULL) {
        cmp = strcmp(title, root->BookName);
        if (cmp < 0) root = root->left;
        else if (cmp > 0) root = root->right;
        else return root;
    }
    return NULL;
}

static Book* findByAuthor(Book* root, const char* author) {
    Book* hit;

    if (root == NULL) return NULL;
    if (strcmp(author, root->BookAuthor) == 0) return root;
    hit = findByAuthor(root->left, author);
    if (hit != NULL) return hit;
    return findByAuthor(root->right, author);
}

static Book* findByPublisher(Book* root, const char* publisher) {
    Book* hit;

    if (root == NULL) return NULL;
    if (strcmp(publisher, root->publisher) == 0) return root;
    hit = findByPublisher(root->left, publisher);
    if (hit != NULL) return hit;
    return findByPublisher(root->right, publisher);
}

static Book* findByNum(Book* root, int num) {
    Book* hit;

    if (root == NULL) return NULL;
    if (root->BookNum == num) return root;
    hit = findByNum(root->left, num);
    if (hit != NULL) return hit;
    return findByNum(root->right, num);
}

Book* addBook(const char* _BookName, Book* root) {
    char author[BOOK_AUTHOR];
    char publisher[BOOK_PUBLISHER];
    int num = 0;
    Book* node;

    if (findByTitle(root, _BookName) != NULL) {
        printf("같은 책이 있습니다.\n");
        return root;
    }
    if (!askLine("지은이", author, sizeof author)) return root;
    if (!askLine("출판사", publisher, sizeof publisher)) return root;
    for (;;) {
        printf("책 고유번호 : \n");
        if (!readInt(&num)) {
            if (feof(stdin)) return root;
            printf("숫자를 입력해주세요.\n");
            continue;
        }
        if (num <= 0) {
            printf("1 이상의 숫자를 입력해주세요.\n");
            continue;
        }
        if (findByNum(root, num) != NULL) {
            printf("같은 고유번호가 있습니다.\n");
            continue;
        }
        break;
    }

    node = newBook(_BookName, author, publisher, num, 1); // 새로 등록한 책은 대여 가능
    if (node == NULL) {
        printf("메모리 할당에 실패했습니다.\n");
        return root;
    }
    return insertNode(root, node);
}

static void printInOrder(Book* root) {
    if (root == NULL) return;
    printInOrder(root->left);
    printf("[%d] 책 번호 : %d / 책 이름 : %s / 지은이 : %s / 출판사 : %s\n",
        ++count, root->BookNum, root->BookName, root->BookAuthor, root->publisher);
    printInOrder(root->right);
}

void searchAll(Book* root) {
    if (root == NULL) {
        printf("등록된 책이 없습니다.\n");
        return;
    }
    count = 0; // 조회할 때마다 1번부터 다시 센다
    printInOrder(root);
}

Book* searchBook(Book* root) {
    int num = 0;
    char keyword[256];

    if (root == NULL) return NULL;

    for (;;) {
        printf("검색 방법\n");
        printf("1. 제목 2. 지은이 3. 출판사\n");
        if (!readInt(&num)) {
            if (feof(stdin)) return NULL;
            printf("다시 입력해주세요.\n");
            continue;
        }
        switch (num) {
        case 1:
            if (!askLine("제목 입력", keyword, sizeof keyword)) return NULL;
            return findByTitle(root, keyword);
        case 2:
            if (!askLine("지은이 입력", keyword, sizeof keyword)) return NULL;
            return findByAuthor(root, keyword);
        case 3:
            if (!askLine("출판사 입력", keyword, sizeof keyword)) return NULL;
            return findByPublisher(root, keyword);
        default:
            printf("다시 입력해주세요.\n");
            continue;
        }
    }
}

static Book* findMin(Book* root) {
    while (root->left != NULL) root = root->left;
    return root;
}

/* 제목이 title인 노드를 지우고 새 루트를 반환 */
Book* deleteBook(Book* root, const char* title) {
    int cmp;

    if (root == NULL) return NULL;
    cmp = strcmp(title, root->BookName);
    if (cmp < 0) {
        root->left = deleteBook(root->left, title);
    }
    else if (cmp > 0) {
        root->right = deleteBook(root->right, title);
    }
    else {
        if (root->left != NULL && root->right != NULL) {
            /* 자식이 둘이면 오른쪽 서브트리의 가장 작은 노드를 끌어올린다 */
            Book* succ = findMin(root->right);
            char succName[BOOK_NAME];
            snprintf(succName, sizeof succName, "%s", succ->BookName);
            snprintf(root->BookName, BOOK_NAME, "%s", succ->BookName);
            snprintf(root->BookAuthor, BOOK_AUTHOR, "%s", succ->BookAuthor);
            snprintf(root->publisher, BOOK_PUBLISHER, "%s", succ->publisher);
            root->BookNum = succ->BookNum;
            root->BookRent = succ->BookRent;
            root->right = deleteBook(root->right, succName);
        }
        else {
            Book* child = (root->left != NULL) ? root->left : root->right;
            free(root);
            return child;
        }
    }
    return root;
}

void freeTree(Book* root) {
    if (root == NULL) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

/* ---------- 메뉴 기능 ---------- */

Book* modifyBook(Book* root) {
    int num = 0;
    char buf[256];
    Book* find;

    if (root == NULL) {
        printf("등록된 책이 없습니다.\n");
        return root;
    }
    find = searchBook(root);
    if (find == NULL) {
        printf("해당 도서가 없습니다.\n");
        return root;
    }

    printf("수정할 책: %s / 지은이: %s / 출판사: %s\n", find->BookName, find->BookAuthor, find->publisher);
    printf("수정할 부분 선택\n");
    printf("1. 제목 2. 지은이 3. 출판사 0. 취소\n");
    if (!readInt(&num)) {
        if (!feof(stdin)) printf("숫자를 입력해주세요.\n");
        return root;
    }
    switch (num) {
    case 0:
        printf("수정을 취소했습니다.\n");
        break;
    case 1: {
        /* 제목은 트리의 정렬 기준이라 노드를 빼서 새 제목으로 다시 넣어야 한다 */
        char author[BOOK_AUTHOR];
        char publisher[BOOK_PUBLISHER];
        int bookNum = find->BookNum;
        int rent = find->BookRent;
        Book* node;

        if (!askLine("수정할 제목", buf, BOOK_NAME)) return root;
        if (strcmp(buf, find->BookName) == 0) {
            printf("같은 제목입니다.\n");
            break;
        }
        if (findByTitle(root, buf) != NULL) {
            printf("같은 제목이 있습니다.\n");
            break;
        }
        snprintf(author, sizeof author, "%s", find->BookAuthor);
        snprintf(publisher, sizeof publisher, "%s", find->publisher);
        root = deleteBook(root, find->BookName);
        node = newBook(buf, author, publisher, bookNum, rent);
        if (node == NULL) {
            printf("메모리 할당에 실패했습니다.\n");
            break;
        }
        root = insertNode(root, node);
        printf("수정 완료\n");
        break;
    }
    case 2:
        if (!askLine("수정할 지은이", find->BookAuthor, BOOK_AUTHOR)) return root;
        printf("수정 완료\n");
        break;
    case 3:
        if (!askLine("수정할 출판사", find->publisher, BOOK_PUBLISHER)) return root;
        printf("수정 완료\n");
        break;
    default:
        printf("없는 메뉴\n");
        break;
    }
    return root;
}

void rent_returnBook(Book* root) {
    Book* find;

    if (root == NULL) {
        printf("대여할 책이 없습니다.\n");
        pauseScreen();
        return;
    }
    for (;;) {
        int num = 0;
        int answer;

        find = searchBook(root);
        if (find == NULL) {
            printf("\n없거나 잘못 입력하셨습니다.\n");
            pauseScreen();
            return;
        }
        printf("\n\t===책 정보===\n");
        printf("책 제목: %s\t/", find->BookName);
        printf("지은이: %s\t/", find->BookAuthor);
        printf("출판사: %s/\t", find->publisher);
        if (find->BookRent == 1) printf("대여 가능 책\n");
        else printf("대여 불가능 책\n");
        printf("1. 대여 2. 반납 0. 취소\n");

        if (!readInt(&num)) {
            if (feof(stdin)) return;
            printf("다시 입력하세요.\n");
            continue;
        }
        if (num == 0) return;

        if (num == 1) {
            if (find->BookRent != 1) {
                printf("대여 중인 책입니다.\n");
            }
            else {
                printf("대여 가능한 책\n");
                answer = askYesNo("대여 하시겠습니까?");
                if (answer == 1) {
                    find->BookRent = 0; // 대여 불가로 변환
                    printf("대여 하셨습니다.\n");
                }
                else if (answer == 0) {
                    printf("대여를 취소하셨습니다.\n");
                }
                else {
                    printf("제대로 된 키를 입력해주세요.\n");
                    continue;
                }
            }
        }
        else if (num == 2) {
            if (find->BookRent != 0) {
                printf("대여되지 않은 책입니다.\n");
            }
            else {
                answer = askYesNo("반납 하시겠습니까?");
                if (answer == 1) {
                    find->BookRent = 1; // 대여 가능으로 변환
                    printf("반납 완료되었습니다.\n");
                }
                else if (answer == 0) {
                    printf("취소 하셨습니다.\n");
                }
                else {
                    printf("제대로 된 키를 입력해주세요.\n");
                    continue;
                }
            }
        }
        else {
            printf("다시 입력하세요.\n");
            continue;
        }

        answer = askYesNo("대여를 더 하시겠습니까?");
        if (answer == 1) continue;
        if (answer == 0) return;
        printf("잘못 입력 하셨습니다.\n");
        pauseScreen();
        return;
    }
}

int main(void) {
    int num = 0; // 사용자가 메뉴에서 고른 번호
    Book* root = NULL;
    char title[BOOK_NAME];

    for (;;) {
        clearScreen();
        printf("===메뉴선택===\n");
        printf("[1] 책 등록 [2] 전체 조회 [3] 책 검색 [4] 책 정보 수정 [5] 책 삭제 [6] 도서 반납 및 대여 [0] 종료\n");
        if (!readInt(&num)) {
            if (feof(stdin)) break;
            printf("숫자를 입력해주세요.\n");
            continue;
        }
        switch (num) {
        case 0:
            freeTree(root);
            return 0;
        case 1:
            if (!askLine("제목", title, sizeof title)) { freeTree(root); return 0; }
            root = addBook(title, root);
            pauseScreen();
            break;
        case 2:
            searchAll(root);
            pauseScreen();
            break;
        case 3: {
            Book* book = searchBook(root);
            if (book != NULL) {
                printf("책 이름 : %s\n", book->BookName);
                printf("지은이 : %s\n", book->BookAuthor);
                printf("출판사 : %s\n", book->publisher);
                printf("책 고유번호 : %d\n", book->BookNum);
                if (book->BookRent == 1) printf("책 대여 가능\n");
                else printf("책 대여 불가\n");
            }
            else {
                printf("해당 도서가 없습니다.\n");
            }
            pauseScreen();
            break;
        }
        case 4:
            root = modifyBook(root);
            pauseScreen();
            break;
        case 5:
            if (root == NULL) {
                printf("등록된 책이 없습니다.\n");
                pauseScreen();
                break;
            }
            if (!askLine("삭제할 책 제목", title, sizeof title)) { freeTree(root); return 0; }
            if (findByTitle(root, title) == NULL) {
                printf("해당 도서가 없습니다.\n");
            }
            else {
                root = deleteBook(root, title);
                printf("삭제 완료\n");
            }
            pauseScreen();
            break;
        case 6:
            rent_returnBook(root);
            break;
        default:
            printf("====없는 메뉴====\n");
            printf("다시 입력해주세요.\n");
            continue;
        }
    }
    freeTree(root);
    return 0;
}
