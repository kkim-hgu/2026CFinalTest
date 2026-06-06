# 최종 테스트: OTT 콘텐츠 평점 관리 프로그램

## 코드 작성시 주의 사항

소스 코드 맨 위에 학번과 이름을 적고, 아너코드 선언문을 직접 입력할 것!
> 나 OOO는 하나님과 사람 앞에서 정직하고 성실하게 코딩 테스트를 수행하겠습니다.


## 1. 문제 개요

OTT 플랫폼에서 시청하는 콘텐츠 정보를 관리하는 프로그램을 작성하시오.

프로그램은 `contents.txt` 파일에서 콘텐츠 정보를 읽어오고, 사용자가 메뉴를 통해 콘텐츠를 추가, 조회, 검색, 수정, 삭제, 시청 횟수 증가 및 통계 출력 기능을 수행할 수 있어야 한다.

---

## 2. 메뉴 구성

```text
===== OTT Content Manager =====
1. List
2. Add
3. Search
4. Edit
5. Remove
6. Update Views
7. Report
0. Save and Exit
Select menu:
```

---

## 3. 데이터 구조

```c
#define MAX_CONTENTS 100
#define PLATFORM_COUNT 5
#define GENRE_COUNT 6

char* platforms[PLATFORM_COUNT] = {
    "Netflix",
    "Disney+",
    "TVING",
    "Coupang Play",
    "Wavve"
};

char* genres[GENRE_COUNT] = {
    "Drama",
    "Action",
    "Comedy",
    "Thriller",
    "SF",
    "Documentary"
};

typedef struct{
    char title[100];
    char review[201];
    int platform;
    int genre;
    int episodes;
    float rating;
    int views;
    int recommended;
} CONTENT;
```

---

## 4. 플랫폼 번호

| 번호 | 플랫폼 |
|---:|---|
| 0 | Netflix |
| 1 | Disney+ |
| 2 | TVING |
| 3 | Coupang Play |
| 4 | Wavve |

---

## 5. 장르 번호

| 번호 | 장르 |
|---:|---|
| 0 | Drama |
| 1 | Action |
| 2 | Comedy |
| 3 | Thriller |
| 4 | SF |
| 5 | Documentary |

---

## 6. 파일 형식

파일 이름은 `contents.txt`이다.

콘텐츠 하나는 3줄로 저장된다.

```text
제목
한줄평
플랫폼 장르 회차 평점 시청횟수 추천여부
```

예시:

```text
오징어 게임
시즌1의 충격은 아직도 잊을 수 없다.
0 3 9 4.8 15 1
```

---

## 7. 함수별 정리

| 함수 | 파라미터 | 리턴값 | 수행 내용 개요 | 제공 여부 |
|---|---|---|---|---|
| `printMenu` | 없음 | 없음 | 메인 메뉴를 출력한다. | 제공 |
| `removeNewline` | `char* str` | 없음 | 문자열 끝의 개행 문자를 제거한다. | 제공 |
| `printPlatformMenu` | 없음 | 없음 | 플랫폼 번호 목록을 출력한다. | 제공 |
| `printGenreMenu` | 없음 | 없음 | 장르 번호 목록을 출력한다. | 제공 |
| `printOneContent` | `CONTENT* p`, `int index` | 없음 | 콘텐츠 하나의 정보를 간단히 출력한다. | 제공 |
| `printOneContentDetail` | `CONTENT* p`, `int index` | 없음 | 콘텐츠 하나의 정보를 자세히 출력한다. | 제공 |
| `loadContents` | `CONTENT* list[]` | 읽어온 콘텐츠 개수 | `contents.txt`에서 데이터를 읽고 동적 할당하여 배열에 저장한다. | 제공 |
| `saveContents` | `CONTENT* list[]`, `int count` | 없음 | 현재 콘텐츠 목록을 `contents.txt`에 저장한다. | 제공 |
| `listContents` | `CONTENT* list[]`, `int count` | 없음 | 전체 콘텐츠 목록을 출력한다. | 제공 |
| `addContent` | `CONTENT* list[]`, `int count` | 변경된 콘텐츠 개수 | 새 콘텐츠를 입력받아 추가한다. | 제공 |
| `searchContent` | `CONTENT* list[]`, `int count` | 없음 | 제목 키워드로 콘텐츠를 검색한다. | 직접 구현 |
| `editContent` | `CONTENT* list[]`, `int count` | 없음 | 선택한 콘텐츠 정보를 수정한다. | 직접 구현 |
| `removeContent` | `CONTENT* list[]`, `int count` | 변경된 콘텐츠 개수 | 선택한 콘텐츠를 삭제하고 배열을 앞으로 이동한다. | 직접 구현 |
| `updateViews` | `CONTENT* list[]`, `int count` | 없음 | 선택한 콘텐츠의 시청 횟수를 증가시킨다. | 직접 구현 |
| `printReport` | `CONTENT* list[]`, `int count` | 없음 | 전체 통계, 플랫폼별 통계, 장르별 통계, Top 3, 최다 시청 콘텐츠를 출력한다. | 직접 구현 |

---

## 8. 기능

### 1. List (완성코드 제공)

저장된 모든 콘텐츠 정보를 출력한다.

### 2. Add (완성코드 제공)

새로운 콘텐츠를 추가한다.

입력 항목:

- 제목
- 한줄평
- 플랫폼 번호
- 장르 번호
- 회차 수
- 평점
- 시청 횟수
- 추천 여부

### 3. Search (코드 직접 완성)

제목에 포함된 키워드로 콘텐츠를 검색한다.

### 4. Edit (코드 직접 완성)

선택한 콘텐츠의 정보를 수정한다.

### 5. Remove (코드 직접 완성)

선택한 콘텐츠를 삭제한다.

삭제할 때는 먼저 `free()`로 메모리를 해제한 후, 뒤쪽 배열 요소를 한 칸씩 앞으로 이동한다.

```c
free(list[no]);

for(i=no; i<count-1; i++){
    list[i] = list[i+1];
}
```

### 6. Update Views (코드 직접 완성)

선택한 콘텐츠의 `views` 값을 증가시킨다.

### 7. Report (코드 직접 완성)

다음 정보를 출력한다.

- 전체 콘텐츠 수
- 평균 평점
- 추천 콘텐츠 수
- 플랫폼별 콘텐츠 수
- 장르별 콘텐츠 수
- 평점 Top 3 콘텐츠
- 가장 많이 시청한 콘텐츠

### 8. My menu (코드 직접 완성)

자신이 직접 설계한 기능을 수행한다.

### 0. Save and Exit (완성코드 제공)

현재 데이터를 `contents.txt`에 저장하고 프로그램을 종료한다.

---

## 9. 제출 파일 (github classroom assignment에서 제출)

- 최종 완성된 `main.c` 소스 코드
- 변경된 `contents.txt`
- 실행 결과 화면 캡처 이미지 (screenshots 폴더에 저장)
- README.md 파일에 자신이 구현한 메뉴 별 설명과 화면 캡쳐 이미지에 대한 설명 추가

## 10. 구글 설문 제출
- 아래 링크를 통해 이번 Final Test 수행 관련 내용을 제출해야 함
- Link: https://forms.gle/68BRVtwwLnEJwnU77

