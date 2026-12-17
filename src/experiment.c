#include "experiment.h"

// Таймер + псевдо рандом
double wtime(void){
    struct timeval t;
    gettimeofday(&t, NULL);
    return (double)t.tv_sec + (double)t.tv_usec * 1E-6;
}

int getrand(int min, int max){
    return (int)((double)rand() / (RAND_MAX + 1.0) * (max - min)) + min;
}

// Заполнение
static minheap *fill_minheap(int n){
    minheap *heap = minheap_create(n);
    for (int i = 0; i < n; i++)
        minheap_insert(heap, getrand(10000, 200000), NULL);
    return heap;
}

static PairHeap *fill_pairheap(int n, PairNode **refs){
    PairHeap *heap = PairHeap_create();
    for (int i = 0; i < n; i++) {
        PairNode *node = PairHeap_insert(heap, getrand(10000, 200000), 'x');
        if (refs)
            refs[i] = node;
    }
    return heap;
}

// Медиана
static int cmp_double(const void *a, const void *b){
    double x = *(const double *)a;
    double y = *(const double *)b;
    return (x > y) - (x < y);
}

static double median(double *arr, int n){
    qsort(arr, (size_t)n, sizeof(double), cmp_double);
    if (n % 2 == 1)
        return arr[n / 2];
    return 0.5 * (arr[n / 2 - 1] + arr[n / 2]);
}

// Перемешивание - каждый индекс ровно один раз
static void shuffle_indices(int *idx, int n){
    for (int k = 0; k < n; k++)
        idx[k] = k;
    for (int k = n - 1; k > 0; k--) {
        int j = rand() % (k + 1);
        int tmp = idx[k];
        idx[k] = idx[j];
        idx[j] = tmp;
    }
}

// Параметры 
#define BATCH_EXTRACT 10000
#define DEC_BATCH     10000
#define ITERATIONS    20
#define WARMUP        3

void run_experiment_1(void){
    int sizes[] = {50000, 100000, 150000, 200000};
    int num_sizes = (int)(sizeof(sizes) / sizeof(sizes[0]));

    printf("Таблица 1: Стоимость одной операции (усреднение по батчу)\n");
    printf("%-10s \t%-18s \t%-18s \t%-18s \t%-18s\n",
           "N",
           "minheap_extract",
           "pairheap_extract",
           "minheap_decrease",
           "pairheap_decrease");

    for (int s = 0; s < num_sizes; s++) {
        int n = sizes[s];

        double *mh_ext = malloc((size_t)ITERATIONS * sizeof(double));
        double *ph_ext = malloc((size_t)ITERATIONS * sizeof(double));
        double *mh_dec = malloc((size_t)ITERATIONS * sizeof(double));
        double *ph_dec = malloc((size_t)ITERATIONS * sizeof(double));

        PairNode **refs = malloc((size_t)n * sizeof *refs);
        PairNode **garbage = malloc((size_t)BATCH_EXTRACT * sizeof *garbage);
        int *idxs = malloc((size_t)n * sizeof *idxs);

        for (int iter = 0; iter < ITERATIONS + WARMUP; iter++) {
            srand(12345 + iter);

            shuffle_indices(idxs, n);

            // minheap extractmin: батч
            minheap *mh = fill_minheap(n);
            double t0 = wtime();
            for (int k = 0; k < BATCH_EXTRACT && mh->size > 0; k++)
                minheap_extractmin(mh, NULL);
            double t1 = wtime();
            minheap_free(mh);
            if (iter >= WARMUP)
                mh_ext[iter - WARMUP] = (t1 - t0) / BATCH_EXTRACT;

            // pairheap extractmin: батч
            PairHeap *ph = fill_pairheap(n, NULL);
            PairNode *warm = PairHeap_extractMin(ph);
            free(warm);
            int g = 0;
            t0 = wtime();
            for (int k = 0; k < BATCH_EXTRACT && ph->root != NULL; k++)
                garbage[g++] = PairHeap_extractMin(ph);
            t1 = wtime();
            PairHeap_destroy(ph);
            for (int k = 0; k < g; k++)
                free(garbage[k]);
            if (iter >= WARMUP)
                ph_ext[iter - WARMUP] = (t1 - t0) / BATCH_EXTRACT;

            // minheap decrease: ключ -> 0, индексы уникальные
            mh = fill_minheap(n);
            t0 = wtime();
            for (int k = 0; k < DEC_BATCH; k++)
                minheap_decrease_key_at(mh, (size_t)idxs[k], 0);
            t1 = wtime();
            minheap_free(mh);
            if (iter >= WARMUP)
                mh_dec[iter - WARMUP] = (t1 - t0) / DEC_BATCH;

            // pairheap decrease: ключ -> 0, те же индексы
            ph = fill_pairheap(n, refs);
            t0 = wtime();
            for (int k = 0; k < DEC_BATCH; k++) {
                PairNode *node = refs[idxs[k]];
                PairHeap_decreaseKey(ph, node, 0);
            }
            t1 = wtime();
            PairHeap_destroy(ph);
            if (iter >= WARMUP)
                ph_dec[iter - WARMUP] = (t1 - t0) / DEC_BATCH;
        }

        free(refs);
        free(garbage);
        free(idxs);

        printf("%-10d \t%-18.9f \t%-18.9f \t%-18.9f \t%-18.9f\n",
               n,
               median(mh_ext, ITERATIONS),
               median(ph_ext, ITERATIONS),
               median(mh_dec, ITERATIONS),
               median(ph_dec, ITERATIONS));

        free(mh_ext); free(ph_ext); free(mh_dec); free(ph_dec);
    }
    printf("\n");
}

void run_experiment_2(void){
    int sizes[] = {50000, 100000, 150000, 200000};
    int num_sizes = (int)(sizeof(sizes) / sizeof(sizes[0]));

    printf("Таблица 2: Суммарное время N операций / N (амортизированно на операцию)\n");
    printf("%-10s \t%-18s \t%-18s \t%-18s \t%-18s\n",
           "N",
           "minheap_extract",
           "pairheap_extract",
           "minheap_decrease",
           "pairheap_decrease");

    for (int s = 0; s < num_sizes; s++) {
        int n = sizes[s];
        srand(12345);

        int *ridx = malloc((size_t)n * sizeof *ridx);
        PairNode **refs = malloc((size_t)n * sizeof *refs);
        PairNode **garbage = malloc((size_t)n * sizeof *garbage);

        // Уникальные индексы
        shuffle_indices(ridx, n);

        // minheap extract все
        minheap *mh = fill_minheap(n);
        double t0 = wtime();
        while (mh->size > 0)
            minheap_extractmin(mh, NULL);
        double t1 = wtime();
        double mh_ext = (t1 - t0) / n;
        minheap_free(mh);

        // pairheap extract все
        PairHeap *ph = fill_pairheap(n, NULL);
        int g = 0;
        t0 = wtime();
        while (ph->root != NULL)
            garbage[g++] = PairHeap_extractMin(ph);
        t1 = wtime();
        PairHeap_destroy(ph);
        for (int k = 0; k < g; k++)
            free(garbage[k]);
        double ph_ext = (t1 - t0) / n;

        // minheap decrease все: ключ -> 0
        mh = fill_minheap(n);
        t0 = wtime();
        for (int k = 0; k < n; k++)
            minheap_decrease_key_at(mh, (size_t)ridx[k], 0);
        t1 = wtime();
        double mh_dec = (t1 - t0) / n;
        minheap_free(mh);

        // pairheap decrease все: ключ -> 0
        ph = fill_pairheap(n, refs);
        t0 = wtime();
        for (int k = 0; k < n; k++) {
            PairNode *node = refs[ridx[k]];
            PairHeap_decreaseKey(ph, node, 0);
        }
        t1 = wtime();
        double ph_dec = (t1 - t0) / n;
        PairHeap_destroy(ph);

        printf("%-10d \t%-18.9f \t%-18.9f \t%-18.9f \t%-18.9f\n",
               n, mh_ext, ph_ext, mh_dec, ph_dec);

        free(refs);
        free(ridx);
        free(garbage);
    }
    printf("\n");
}