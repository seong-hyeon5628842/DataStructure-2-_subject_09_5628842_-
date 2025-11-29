#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 50
#define MAX_LINE_LEN 200
#define NUM_TRIALS 10    // ★제출용: 1000회 반복

// ---------------------------------------------------------
// [0] 구조체 및 전역 변수
// ---------------------------------------------------------
typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    char gender;
    int korean;
    int english;
    int math;
    int total_score;
} Student;

unsigned long long g_comp_count = 0; // 비교 횟수 카운터

typedef int (*CompareFunc)(const Student* a, const Student* b);

// ---------------------------------------------------------
// [1] 비교 함수들 (안전장치 추가됨)
// ---------------------------------------------------------
int cmp_id_asc(const Student* a, const Student* b) {
    if (!a || !b) return 0; // 안전장치
    g_comp_count++;
    return a->id - b->id;
}
int cmp_id_desc(const Student* a, const Student* b) {
    if (!a || !b) return 0;
    g_comp_count++;
    return b->id - a->id;
}

int cmp_name_asc(const Student* a, const Student* b) {
    if (!a || !b) return 0;
    g_comp_count++;
    return strcmp(a->name, b->name);
}
int cmp_name_desc(const Student* a, const Student* b) {
    if (!a || !b) return 0;
    g_comp_count++;
    return strcmp(b->name, a->name);
}

int cmp_gender_asc(const Student* a, const Student* b) {
    if (!a || !b) return 0;
    g_comp_count++;
    return a->gender - b->gender;
}

int cmp_score_desc(const Student* a, const Student* b) {
    if (!a || !b) return 0;
    g_comp_count++;
    // 총점 -> 국어 -> 영어 -> 수학 순 비교
    if (a->total_score != b->total_score) return b->total_score - a->total_score;
    if (a->korean != b->korean) return b->korean - a->korean;
    if (a->english != b->english) return b->english - a->english;
    return b->math - a->math;
}

// 유틸리티: Swap
void swap(Student* a, Student* b) {
    Student temp = *a; *a = *b; *b = temp;
}

// ---------------------------------------------------------
// [2] 정렬 알고리즘 (9종)
// ---------------------------------------------------------

// 1. Bubble Sort (Stable)
void bubble_sort(Student arr[], int n, CompareFunc cmp) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (cmp(&arr[j], &arr[j + 1]) > 0) swap(&arr[j], &arr[j + 1]);
        }
    }
}

// 2. Selection Sort
void selection_sort(Student arr[], int n, CompareFunc cmp) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (cmp(&arr[j], &arr[min_idx]) < 0) min_idx = j;
        }
        if (min_idx != i) swap(&arr[i], &arr[min_idx]);
    }
}

// 3. Insertion Sort (Stable)
void insertion_sort(Student arr[], int n, CompareFunc cmp) {
    for (int i = 1; i < n; i++) {
        Student key = arr[i];
        int j = i - 1;
        while (j >= 0 && cmp(&arr[j], &key) > 0) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// 4. Shell Sort (★과제 B: Ciura Gap 최적화)
void shell_sort(Student arr[], int n, CompareFunc cmp) {
    int gaps[] = { 701, 301, 132, 57, 23, 10, 4, 1 };
    int n_gaps = 8;

    for (int g = 0; g < n_gaps; g++) {
        int gap = gaps[g];
        for (int i = gap; i < n; i++) {
            Student temp = arr[i];
            int j;
            for (j = i; j >= gap && cmp(&arr[j - gap], &temp) > 0; j -= gap)
                arr[j] = arr[j - gap];
            arr[j] = temp;
        }
    }
}

// 5. Quick Sort (★과제 B: Median-of-3 최적화 + 인덱스 보호)
void quick_sort_recursive(Student arr[], int left, int right, CompareFunc cmp) {
    if (left >= right) return;

    // Median-of-3 Selection
    int mid = (left + right) / 2;
    if (cmp(&arr[left], &arr[mid]) > 0) swap(&arr[left], &arr[mid]);
    if (cmp(&arr[left], &arr[right]) > 0) swap(&arr[left], &arr[right]);
    if (cmp(&arr[mid], &arr[right]) > 0) swap(&arr[mid], &arr[right]);

    swap(&arr[mid], &arr[right - 1]); // Pivot hide
    Student pivot = arr[right - 1];

    int i = left;
    int j = right - 1;

    while (1) {
        // [수정] i < right, j > left 조건을 추가하여 배열 이탈 방지
        while (i < right && cmp(&arr[++i], &pivot) < 0);
        while (j > left && cmp(&arr[--j], &pivot) > 0);

        if (i >= j) break;
        swap(&arr[i], &arr[j]);
    }
    swap(&arr[i], &arr[right - 1]); // Pivot restore

    quick_sort_recursive(arr, left, i - 1, cmp);
    quick_sort_recursive(arr, i + 1, right, cmp);
}
void quick_sort(Student arr[], int n, CompareFunc cmp) {
    quick_sort_recursive(arr, 0, n - 1, cmp);
}

// 6. Heap Sort
void heapify(Student arr[], int n, int i, CompareFunc cmp) {
    int largest = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;

    if (l < n && cmp(&arr[l], &arr[largest]) > 0) largest = l;
    if (r < n && cmp(&arr[r], &arr[largest]) > 0) largest = r;

    if (largest != i) {
        swap(&arr[i], &arr[largest]);
        heapify(arr, n, largest, cmp);
    }
}
void heap_sort(Student arr[], int n, CompareFunc cmp) {
    for (int i = n / 2 - 1; i >= 0; i--) heapify(arr, n, i, cmp);
    for (int i = n - 1; i > 0; i--) {
        swap(&arr[0], &arr[i]);
        heapify(arr, i, 0, cmp);
    }
}

// 7. Merge Sort (Stable)
void merge(Student arr[], int l, int m, int r, CompareFunc cmp) {
    int n1 = m - l + 1;
    int n2 = r - m;
    Student* L = (Student*)malloc(n1 * sizeof(Student));
    Student* R = (Student*)malloc(n2 * sizeof(Student));

    for (int i = 0; i < n1; i++) L[i] = arr[l + i];
    for (int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (cmp(&L[i], &R[j]) <= 0) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
    free(L); free(R);
}
void merge_sort_rec(Student arr[], int l, int r, CompareFunc cmp) {
    if (l < r) {
        int m = l + (r - l) / 2;
        merge_sort_rec(arr, l, m, cmp);
        merge_sort_rec(arr, m + 1, r, cmp);
        merge(arr, l, m, r, cmp);
    }
}
void merge_sort(Student arr[], int n, CompareFunc cmp) {
    merge_sort_rec(arr, 0, n - 1, cmp);
}

// 8. Radix Sort (ID ASC Only)
void radix_sort(Student arr[], int n, CompareFunc cmp) {
    // ID 오름차순이 아니면 실행 불가
    if (cmp != cmp_id_asc) return;

    Student* output = (Student*)malloc(n * sizeof(Student));
    int max_id = 0;
    for (int i = 0; i < n; i++) if (arr[i].id > max_id) max_id = arr[i].id;

    for (int exp = 1; max_id / exp > 0; exp *= 10) {
        int count[10] = { 0 };
        for (int i = 0; i < n; i++) count[(arr[i].id / exp) % 10]++;
        for (int i = 1; i < 10; i++) count[i] += count[i - 1];
        for (int i = n - 1; i >= 0; i--) {
            output[count[(arr[i].id / exp) % 10] - 1] = arr[i];
            count[(arr[i].id / exp) % 10]--;
        }
        for (int i = 0; i < n; i++) arr[i] = output[i];
    }
    free(output);
}

// 9. Tree Sort (★과제 B: AVL Tree 최적화)
typedef struct AVLNode {
    Student data;
    struct AVLNode* left;
    struct AVLNode* right;
    int height;
} AVLNode;

int max_int(int a, int b) { return (a > b) ? a : b; }
int get_height(AVLNode* N) { return (N == NULL) ? 0 : N->height; }
int getBalance(AVLNode* N) { return (N == NULL) ? 0 : get_height(N->left) - get_height(N->right); }

AVLNode* newAVLNode(Student item) {
    AVLNode* node = (AVLNode*)malloc(sizeof(AVLNode));
    node->data = item;
    node->left = node->right = NULL;
    node->height = 1;
    return node;
}

AVLNode* rightRotate(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;
    x->right = y; y->left = T2;
    y->height = max_int(get_height(y->left), get_height(y->right)) + 1;
    x->height = max_int(get_height(x->left), get_height(x->right)) + 1;
    return x;
}

AVLNode* leftRotate(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;
    y->left = x; x->right = T2;
    x->height = max_int(get_height(x->left), get_height(x->right)) + 1;
    y->height = max_int(get_height(y->left), get_height(y->right)) + 1;
    return y;
}

AVLNode* insertAVL(AVLNode* node, Student key, CompareFunc cmp) {
    if (node == NULL) return newAVLNode(key);

    if (cmp(&key, &node->data) < 0) node->left = insertAVL(node->left, key, cmp);
    else if (cmp(&key, &node->data) > 0) node->right = insertAVL(node->right, key, cmp);
    else return node; // 중복 불가

    node->height = 1 + max_int(get_height(node->left), get_height(node->right));
    int balance = getBalance(node);

    if (balance > 1 && cmp(&key, &node->left->data) < 0) return rightRotate(node);
    if (balance < -1 && cmp(&key, &node->right->data) > 0) return leftRotate(node);
    if (balance > 1 && cmp(&key, &node->left->data) > 0) { node->left = leftRotate(node->left); return rightRotate(node); }
    if (balance < -1 && cmp(&key, &node->right->data) < 0) { node->right = rightRotate(node->right); return leftRotate(node); }

    return node;
}

void storeSortedAVL(AVLNode* root, Student arr[], int* i) {
    if (root != NULL) {
        storeSortedAVL(root->left, arr, i);
        arr[(*i)++] = root->data;
        storeSortedAVL(root->right, arr, i);
    }
}
void freeAVL(AVLNode* root) {
    if (root) { freeAVL(root->left); freeAVL(root->right); free(root); }
}

void tree_sort(Student arr[], int n, CompareFunc cmp) {
    AVLNode* root = NULL;
    for (int i = 0; i < n; i++) root = insertAVL(root, arr[i], cmp);
    int i = 0;
    storeSortedAVL(root, arr, &i);
    freeAVL(root);
}

// ---------------------------------------------------------
// [3] 데이터 로드 (Visual Studio 호환)
// ---------------------------------------------------------
Student* load_students(const char* filename, int* out_count) {
    FILE* fp = NULL;
    // fopen_s 사용
    errno_t err = fopen_s(&fp, filename, "r");

    if (err != 0 || !fp) {
        printf("Error: '%s' 파일을 찾을 수 없습니다.\n", filename);
        return NULL;
    }

    char line[MAX_LINE_LEN];
    int capacity = 2000;
    int count = 0;
    Student* arr = (Student*)malloc(sizeof(Student) * capacity);

    fgets(line, sizeof(line), fp); // 헤더 스킵

    while (fgets(line, sizeof(line), fp)) {
        if (count >= capacity) {
            capacity *= 2;
            Student* temp = (Student*)realloc(arr, sizeof(Student) * capacity);
            if (!temp) { free(arr); fclose(fp); return NULL; }
            arr = temp;
        }
        Student s;
        char* ctx = NULL;
        // strtok_s 사용
        char* token = strtok_s(line, ",", &ctx); if (!token) continue; s.id = atoi(token);
        token = strtok_s(NULL, ",", &ctx); if (!token) continue; strcpy_s(s.name, MAX_NAME_LEN, token);
        token = strtok_s(NULL, ",", &ctx); if (!token) continue; s.gender = token[0];
        token = strtok_s(NULL, ",", &ctx); s.korean = atoi(token);
        token = strtok_s(NULL, ",", &ctx); s.english = atoi(token);
        token = strtok_s(NULL, ",", &ctx); s.math = atoi(token);
        s.total_score = s.korean + s.english + s.math;

        arr[count++] = s;
    }
    fclose(fp);
    *out_count = count;
    return arr;
}

// ---------------------------------------------------------
// [4] 테스트 실행기
// ---------------------------------------------------------
typedef void (*SortFunc)(Student[], int, CompareFunc);

void run_test(const char* alg_name, SortFunc sort_func,
    Student* original_data, int n,
    const char* criteria_name, CompareFunc cmp,
    int is_stable_req, int has_duplicates) {

    // 1. Stable 정렬 요구 시 필터링
    int is_algo_stable = (strcmp(alg_name, "Bubble") == 0 ||
        strcmp(alg_name, "Insert") == 0 ||
        strcmp(alg_name, "Merge") == 0);
    if (is_stable_req && !is_algo_stable) return;

    // 2. Radix 정렬 예외 처리
    if (strcmp(alg_name, "Radix") == 0) {
        if (strcmp(criteria_name, "ID ASC") != 0) return;
    }

    // 3. 중복 데이터 존재 시 힙/트리 정렬 제외
    if (has_duplicates) {
        if (strcmp(alg_name, "Heap") == 0 || strcmp(alg_name, "Tree") == 0) return;
    }

    unsigned long long total_comp = 0;
    clock_t start = clock();

    for (int t = 0; t < NUM_TRIALS; t++) {
        Student* temp = (Student*)malloc(sizeof(Student) * n);
        memcpy(temp, original_data, sizeof(Student) * n);

        g_comp_count = 0;
        sort_func(temp, n, cmp);
        total_comp += g_comp_count;

        free(temp);
    }

    clock_t end = clock();
    double time_sec = (double)(end - start) / CLOCKS_PER_SEC;

    // 메모리 사용량 표기
    char mem_usage[10];
    if (strcmp(alg_name, "Merge") == 0 || strcmp(alg_name, "Tree") == 0 || strcmp(alg_name, "Radix") == 0)
        strcpy_s(mem_usage, sizeof(mem_usage), "High");
    else if (strcmp(alg_name, "Quick") == 0 || strcmp(alg_name, "Shell") == 0)
        strcpy_s(mem_usage, sizeof(mem_usage), "Med");
    else
        strcpy_s(mem_usage, sizeof(mem_usage), "Low");

    printf("[%s] %-12s | Comp: %10llu | Time: %.2fs | Mem: %s\n",
        alg_name, criteria_name, total_comp / NUM_TRIALS, time_sec, mem_usage);
}

// ---------------------------------------------------------
// [5] 메인 함수
// ---------------------------------------------------------
int main() {
    int n = 0;
    Student* data = load_students("dataset_id_ascending.csv", &n);

    if (!data) return 1;

    printf(">>> Dataset Loaded: %d records (dataset_id_ascending.csv)\n", n);
    printf(">>> Trials per Algo: %d\n", NUM_TRIALS);
    printf("========================================================================\n");

    SortFunc algos[] = {
        bubble_sort, selection_sort, insertion_sort,
        shell_sort, quick_sort, heap_sort,
        merge_sort, radix_sort, tree_sort
    };
    const char* names[] = {
        "Bubble", "Select", "Insert",
        "Shell", "Quick", "Heap",
        "Merge", "Radix", "Tree"
    };
    int num_algos = 9;

    // [실험 1] ID (고유값 -> 중복없음)
    printf("\n--- [1] ID Criteria (Unique Data) ---\n");
    for (int i = 0; i < num_algos; i++) run_test(names[i], algos[i], data, n, "ID ASC", cmp_id_asc, 0, 0);

    // [실험 2] NAME (중복 가능 -> 힙/트리 제외)
    printf("\n--- [2] NAME Criteria (May have duplicates) ---\n");
    for (int i = 0; i < num_algos; i++) run_test(names[i], algos[i], data, n, "NAME DESC", cmp_name_desc, 0, 1);

    // [실험 3] GENDER (중복 많음 -> Stable Only + 힙/트리 제외)
    printf("\n--- [3] GENDER Criteria (Stable Sort Only) ---\n");
    for (int i = 0; i < num_algos; i++) run_test(names[i], algos[i], data, n, "GENDER ASC", cmp_gender_asc, 1, 1);

    // [실험 4] GRADE (중복 가능 -> 힙/트리 제외)
    printf("\n--- [4] GRADE Criteria (Total->Kor->Eng->Math) ---\n");
    for (int i = 0; i < num_algos; i++) run_test(names[i], algos[i], data, n, "SCORE DESC", cmp_score_desc, 0, 1);

    free(data);
    return 0;
}