class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size();
        int buckets = 0;

        for (int i = 0; i < n; ++i) {
            if (hamsters[i] == 'H') {
                // Can we place a bucket to the right?
                if (i + 1 < n && hamsters[i + 1] == '.') {
                    ++buckets;
                    // Bucket at i + 1 also feeds hamsters[i + 2] if it's 'H'
                    i += 2;
                }
                // Otherwise, try placing a bucket to the left
                else if (i - 1 >= 0 && hamsters[i - 1] == '.') {
                    ++buckets;
                }
                // Neither side has an empty slot
                else {
                    return -1;
                }
            }
        }

        return buckets;
    }
};