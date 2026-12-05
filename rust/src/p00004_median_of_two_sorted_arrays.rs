/// [4. Median of Two Sorted Arrays](https://leetcode.com/problems/median-of-two-sorted-arrays/)
///
/// Binary-search a cut in the shorter array so the left side holds the smaller
/// `(m + n + 1) / 2` values of the merge. Every value left of the cut is then
/// at most every value right of it, and the median is the cut's edge (or the
/// average of both edges when the combined length is even).
pub fn find_median_sorted_arrays(nums1: Vec<i32>, nums2: Vec<i32>) -> f64 {
    let (a, b) = if nums1.len() <= nums2.len() {
        (nums1.as_slice(), nums2.as_slice())
    } else {
        (nums2.as_slice(), nums1.as_slice())
    };

    let (m, n) = (a.len(), b.len());
    let half = (m + n + 1) / 2;
    let mut lo = 0usize;
    let mut hi = m;

    loop {
        let i = (lo + hi) / 2;
        let j = half - i;

        let left_a = if i == 0 { i32::MIN } else { a[i - 1] };
        let right_a = if i == m { i32::MAX } else { a[i] };
        let left_b = if j == 0 { i32::MIN } else { b[j - 1] };
        let right_b = if j == n { i32::MAX } else { b[j] };

        if left_a <= right_b && left_b <= right_a {
            let left = left_a.max(left_b) as f64;
            if (m + n) % 2 == 1 {
                return left;
            }
            let right = right_a.min(right_b) as f64;
            return (left + right) / 2.0;
        }

        if left_a > right_b {
            hi = i - 1;
        } else {
            lo = i + 1;
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn example_1() {
        assert_eq!(find_median_sorted_arrays(vec![1, 3], vec![2]), 2.0);
    }

    #[test]
    fn example_2() {
        assert_eq!(find_median_sorted_arrays(vec![1, 2], vec![3, 4]), 2.5);
    }

    #[test]
    fn first_array_empty() {
        assert_eq!(find_median_sorted_arrays(vec![], vec![1]), 1.0);
        assert_eq!(find_median_sorted_arrays(vec![], vec![1, 2, 3, 4]), 2.5);
    }

    #[test]
    fn second_array_empty() {
        assert_eq!(find_median_sorted_arrays(vec![2, 3], vec![]), 2.5);
    }

    #[test]
    fn negatives_and_longer_first() {
        assert_eq!(
            find_median_sorted_arrays(vec![1, 3, 5, 7], vec![-2, 4]),
            3.5
        );
    }

    #[test]
    fn one_element_each() {
        assert_eq!(find_median_sorted_arrays(vec![1], vec![2]), 1.5);
    }
}
