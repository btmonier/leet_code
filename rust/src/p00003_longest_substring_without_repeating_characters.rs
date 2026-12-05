/// [3. Longest Substring Without Repeating Characters](https://leetcode.com/problems/longest-substring-without-repeating-characters/)
///
/// Slide a window over the string. `last[c]` stores one past the most recent
/// index of `c`, so a repeat inside the window moves the left edge just past it.
pub fn length_of_longest_substring(s: String) -> i32 {
    let mut last = [0usize; 256];
    let mut left = 0usize;
    let mut best = 0i32;

    for (right, byte) in s.bytes().enumerate() {
        let seen = last[byte as usize];
        if seen > left {
            left = seen;
        }
        last[byte as usize] = right + 1;

        let length = (right - left + 1) as i32;
        if length > best {
            best = length;
        }
    }

    best
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn example_1() {
        assert_eq!(length_of_longest_substring("abcabcbb".to_string()), 3);
    }

    #[test]
    fn example_2() {
        assert_eq!(length_of_longest_substring("bbbbb".to_string()), 1);
    }

    #[test]
    fn example_3() {
        assert_eq!(length_of_longest_substring("pwwkew".to_string()), 3);
    }

    #[test]
    fn empty() {
        assert_eq!(length_of_longest_substring(String::new()), 0);
    }

    #[test]
    fn space() {
        assert_eq!(length_of_longest_substring(" ".to_string()), 1);
    }

    #[test]
    fn symbols() {
        assert_eq!(length_of_longest_substring("a!a".to_string()), 2);
    }
}
