/// <https://leetcode.com/problems/longest-palindromic-substring/>
pub fn longest_palindrome(s: String) -> String {
    let b = s.as_bytes();
    let n = b.len();
    let mut start = 0usize;
    let mut best = 0usize;

    for i in 0..n {
        let mut l = i as isize;
        let mut r = i as isize;
        while l >= 0 && (r as usize) < n && b[l as usize] == b[r as usize] {
            let len = (r - l + 1) as usize;
            if len > best {
                start = l as usize;
                best = len;
            }
            l -= 1;
            r += 1;
        }

        l = i as isize;
        r = i as isize + 1;
        while l >= 0 && (r as usize) < n && b[l as usize] == b[r as usize] {
            let len = (r - l + 1) as usize;
            if len > best {
                start = l as usize;
                best = len;
            }
            l -= 1;
            r += 1;
        }
    }

    s[start..start + best].to_string()
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn example_1() {
        assert_eq!(longest_palindrome("babad".to_string()), "bab");
    }

    #[test]
    fn example_2() {
        assert_eq!(longest_palindrome("cbbd".to_string()), "bb");
    }

    #[test]
    fn one_char() {
        assert_eq!(longest_palindrome("a".to_string()), "a");
    }

    #[test]
    fn two_different() {
        assert_eq!(longest_palindrome("ac".to_string()), "a");
    }

    #[test]
    fn even() {
        assert_eq!(longest_palindrome("abba".to_string()), "abba");
    }

    #[test]
    fn odd() {
        assert_eq!(longest_palindrome("racecar".to_string()), "racecar");
    }

    #[test]
    fn bananas() {
        assert_eq!(longest_palindrome("bananas".to_string()), "anana");
    }
}
