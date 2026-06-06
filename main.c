 /*
학번:
이름:
아너코드 선언: 나 OOO는 하나님과 사람 앞에서 정직하고 성실하게 코딩 테스트를 수행하겠습니다.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
    char review[200];
    int platform;
    int genre;
    int episodes;
    float rating;
    int views;
    int recommended;
} CONTENT;

// 유틸리티 기능 함수들 (완성코드 제공)
void printMenu();
void removeNewline(char* str);
void printPlatformMenu();
void printGenreMenu();
void printOneContent(CONTENT* p, int index);
void printOneContentDetail(CONTENT* p, int index);

// 완성코드로 제공되는 함수들
int loadContents(CONTENT* list[]);
void saveContents(CONTENT* list[], int count);
void listContents(CONTENT* list[], int count);
int addContent(CONTENT* list[], int count);

// 구현해야 하는 함수들
void searchContent(CONTENT* list[], int count);
void editContent(CONTENT* list[], int count);
int removeContent(CONTENT* list[], int count);
void updateViews(CONTENT* list[], int count);
void printReport(CONTENT* list[], int count);

int main(){
    CONTENT* list[MAX_CONTENTS];
    int count, menu;

    count = loadContents(list);
    while(1){
        printMenu();
        scanf("%d", &menu);
        getchar();
        if(menu == 1){
            listContents(list, count);
        }
        else if(menu == 2){
            count = addContent(list, count);
        }
        else if(menu == 3){
            searchContent(list, count);
        }
        else if(menu == 4){
            editContent(list, count);
        }
        else if(menu == 5){
            count = removeContent(list, count);
        }
        else if(menu == 6){
            updateViews(list, count);
        }
        else if(menu == 7){
            printReport(list, count);
        }
        else if(menu == 0){
            saveContents(list, count);
            for(int i=0; i<count; i++){
                free(list[i]);
            }
            printf("Data saved. Bye!\n");
            break;
        }
        else{
            printf("Invalid menu.\n");
        }
    }
    return 0;
}


void printMenu(){
    printf("\n===== OTT Content Manager =====\n");
    printf("1. List\n");
    printf("2. Add\n");
    printf("3. Search\n");
    printf("4. Edit\n");
    printf("5. Remove\n");
    printf("6. Update Views\n");
    printf("7. Report\n");
    printf("0. Save and Exit\n");
    printf("Select menu: ");
}

void removeNewline(char* str){
    int len = strlen(str);
    if(len > 0 && str[len-1] == '\n') str[len-1] = '\0';
}

void printPlatformMenu(){
    printf("\nSelect Platform\n");
    for(int i=0; i<PLATFORM_COUNT; i++){
        printf("%d. %s\n", i, platforms[i]);
    }
}

void printGenreMenu(){
    printf("\nSelect Genre\n");
    for(int i=0; i<GENRE_COUNT; i++){
        printf("%d. %s\n", i, genres[i]);
    }
}

void printOneContent(CONTENT* p, int index){
    printf("[%d] %s", index+1, p->title);
    printf(" (%s, %s)\n", platforms[p->platform], genres[p->genre]);
}

void printOneContentDetail(CONTENT* p, int index){
    printf("\n[%d] %s\n", index+1, p->title);
    printf("Platform  : %s\n", platforms[p->platform]);
    printf("Genre     : %s\n", genres[p->genre]);
    printf("Episodes  : %d\n", p->episodes);
    printf("Rating    : %.1f\n", p->rating);
    printf("Views     : %d\n", p->views);
    printf("Recommend : %s\n", p->recommended ? "Yes" : "No");
    printf("Review    : %s\n", p->review);
}

int loadContents(CONTENT* list[]){
    FILE* fp;
    CONTENT* p;
    int count;
    int result;

    fp = fopen("contents.txt", "r");
    count = 0;
    if(fp == NULL){
        printf("contents.txt file not found. Start with empty list.\n");
        return 0;
    }

    while(count < MAX_CONTENTS){
        p = (CONTENT*)malloc(sizeof(CONTENT));
        if(p == NULL){
            printf("Memory allocation failed.\n");
            break;
        }
        if(fgets(p->title, sizeof(p->title), fp) == NULL){
            free(p);
            break;
        }
        removeNewline(p->title);
        if(fgets(p->review, sizeof(p->review), fp) == NULL){
            free(p);
            break;
        }
        removeNewline(p->review);
        result = fscanf(fp, "%d %d %d %f %d %d",
                        &p->platform,
                        &p->genre,
                        &p->episodes,
                        &p->rating,
                        &p->views,
                        &p->recommended);
        if(result != 6){
            free(p);
            break;
        }
        fgetc(fp);
        list[count] = p;
        count++;
    }
    fclose(fp);
    return count;
}

void saveContents(CONTENT* list[], int count){
    FILE* fp;
    fp = fopen("contents.txt", "w");
    if(fp == NULL){
        printf("File save error.\n");
        return;
    }
    for(int i=0; i<count; i++){
        fprintf(fp, "%s\n", list[i]->title);
        fprintf(fp, "%s\n", list[i]->review);
        fprintf(fp, "%d %d %d %.1f %d %d\n",
                list[i]->platform,
                list[i]->genre,
                list[i]->episodes,
                list[i]->rating,
                list[i]->views,
                list[i]->recommended);
    }
    fclose(fp);
}

void listContents(CONTENT* list[], int count){
    if(count == 0){
        printf("No contents.\n");
        return;
    }
    for(int i=0; i<count; i++){
        printOneContent(list[i], i);
    }
}

int addContent(CONTENT* list[], int count){
    CONTENT* p;
    
    if(count >= MAX_CONTENTS){
        printf("Content list is full.\n");
        return count;
    }

    p = (CONTENT*)malloc(sizeof(CONTENT));
    if(p == NULL){
        printf("Memory allocation failed.\n");
        return count;
    }

    printf("Title: ");
    fgets(p->title, sizeof(p->title), stdin);
    removeNewline(p->title);

    printf("Review: ");
    fgets(p->review, sizeof(p->review), stdin);
    removeNewline(p->review);

    printPlatformMenu();
    printf("Platform number: ");
    scanf("%d", &p->platform);

    printGenreMenu();
    printf("Genre number: ");
    scanf("%d", &p->genre);

    printf("Episodes: ");
    scanf("%d", &p->episodes);

    printf("Rating(0.0~5.0): ");
    scanf("%f", &p->rating);

    printf("Views: ");
    scanf("%d", &p->views);

    printf("Recommended(1: Yes, 0: No): ");
    scanf("%d", &p->recommended);
    getchar();

    list[count] = p;
    count++;

    printf("Content added.\n");

    return count;
}

void searchContent(CONTENT* list[], int count){
    /*
        TODO:
        1. 검색할 제목 키워드를 입력받는다.
        2. 전체 콘텐츠의 title에 키워드가 포함되어 있는지 strstr()로 확인한다.
        3. 일치하는 콘텐츠는 printOneContentDetail()로 출력한다.
        4. 검색 결과가 없으면 안내 메시지("No matching content.")를 출력한다.
    */
    char keyword[100];
    int found = 0;
    
    printf("Enter title keyword: ");
    fgets(keyword, sizeof(keyword), stdin);
    removeNewline(keyword);


   
    
}

void editContent(CONTENT* list[], int count){
    /*
        TODO:
        1. 콘텐츠 목록이 없는 경우 안내 메시지("No contents to edit.")를 출력한다.
        2. 수정할 콘텐츠 번호를 입력받는다.
        3. 번호가 유효하지 않으면 함수를 종료한다.
        4. 선택한 콘텐츠의 내용을 출력한다.
        5. 선택한 콘텐츠의 제목, 한줄평, 플랫폼, 장르, 회차, 평점, 시청횟수, 추천여부를 새로 입력받는다.
    */
    CONTENT* p;
    int no;
    if(count == 0){
        printf("No contents to edit.\n");
        return;
    }
    printf("\nEnter content number to edit: ");
    scanf("%d", &no);
    getchar();
    if(no < 1 || no > count){
        printf("Invalid number.\n");
        return;
    }
    p = list[no-1];
    printOneContentDetail(p, no-1);



}

int removeContent(CONTENT* list[], int count){
    /*
        TODO:
        1. 콘텐츠 목록이 없는 경우 안내 메시지("No contents to remove.")를 출력한다.
        2. 삭제할 콘텐츠 번호를 입력받는다.
        3. 번호가 유효하지 않으면 count를 그대로 반환한다.
        4. 선택한 콘텐츠의 내용을 출력한다.
        5. 선택한 콘텐츠의 메모리를 free()로 해제한다.
        6. 뒤쪽 데이터를 한 칸씩 앞으로 이동한다.
        7. count를 1 감소시켜 반환한다.
    */
    int no;
    if(count == 0){
        printf("No contents to remove.\n");
        return count;
    }
    printf("\nEnter content number to remove: ");
    scanf("%d", &no);
    getchar();
    if(no < 1 || no > count){
        printf("Invalid number.\n");
        return count;
    }
    printOneContentDetail(list[no-1], no-1);





    return count;
}

void updateViews(CONTENT* list[], int count){
    /*
        TODO:
        1. 콘텐츠 목록이 없는 경우 안내 메시지("No contents to update.")를 출력한다.
        2. 시청횟수를 증가시킬 콘텐츠 번호를 입력받는다.
        3. 번호가 유효하지 않으면 리턴한다.
        4. 선택한 콘텐츠의 내용을 출력한다.
        5. 선택한 콘텐츠의 views를 입력받은 숫자만큼 증가시킨다.
    */
    int no, views;
    if(count == 0){
        printf("No contents to update.\n");
        return;
    }
    printf("\nEnter content number to update views: ");
    scanf("%d", &no);
    getchar();
    if(no < 1 || no > count){
        printf("Invalid number.\n");
        return;
    }  
    printOneContentDetail(list[no-1], no-1);


    
}

void printReport(CONTENT* list[], int count){
    /*
        TODO:
        1. 전체 콘텐츠 수를 출력한다.
        2. 평균 평점을 계산하여 출력한다.
        3. 추천 콘텐츠 수를 출력한다.
        4. 플랫폼별 콘텐츠 수를 계산하여 출력한다.
        5. 장르별 콘텐츠 수를 계산하여 출력한다.
        6. 평점 Top 3 콘텐츠를 출력한다.
        7. 최다 시청 콘텐츠를 출력한다.
    */
    int platform_count[PLATFORM_COUNT] = {0};
    int genre_count[GENRE_COUNT] = {0};
    int selected[MAX_CONTENTS] = {0};
    int best_index;
    int most_watched_index = 0;
    int recommended_count = 0;
    float sum_rating = 0.0;
    float average_rating;
    if(count == 0){
        printf("No contents for report.\n");
        return;
    }




    printf("\n===== Report =====\n");
    printf("Total contents       : %d\n", count);
    printf("Average rating       : %.2f\n", average_rating);
    printf("Recommended contents : %d\n", recommended_count);
    
    printf("\n===== Platform Statistics =====\n");
    for(int i=0; i<PLATFORM_COUNT; i++){
        printf("%-12s : %d\n", platforms[i], platform_count[i]);
    }
    
    printf("\n===== Genre Statistics =====\n");
    for(int i=0; i<GENRE_COUNT; i++){
        printf("%-12s : %d\n", genres[i], genre_count[i]);
    }
    
    printf("\n===== Top 3 by Rating =====\n");



    printf("\n===== Most Watched Content =====\n");



}
