typedef long long int64_t;

extern int g_n;
int64_t Sum(int l, int r);

int Query(int l, int64_t sum) {
    int left;
    int right;

    left = l;
    right = g_n;

    while (left < right) {
        int mid;
        mid = left + (right - left + 1) / 2;
        if (Sum(l, mid) <= sum) {
            left = mid;
        } else {
            right = mid - 1;
        }
    }

    return left;
}
