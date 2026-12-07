//! https://leetcode.com/problems/reverse-integer/

pub fn reverse(mut x: i32) -> i32 {
    let mut r = 0;
    while x != 0 {
        let d = x % 10;
        x /= 10;
        // same 32-bit ceiling, don't let it wrap
        if r > 2_147_483_64 || (r == 2_147_483_64 && d > 7) {
            return 0;
        }
        if r < -2_147_483_64 || (r == -2_147_483_64 && d < -8) {
            return 0;
        }
        r = r * 10 + d;
    }
    r
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn examples() {
        assert_eq!(reverse(123), 321);
        assert_eq!(reverse(-123), -321);
        assert_eq!(reverse(120), 21);
    }

    #[test]
    fn edges() {
        assert_eq!(reverse(0), 0);
        assert_eq!(reverse(-10), -1);
        assert_eq!(reverse(1534236469), 0);
        assert_eq!(reverse(i32::MIN), 0);
        assert_eq!(reverse(i32::MAX), 0);
        assert_eq!(reverse(1463847412), 2147483641);
    }
}
