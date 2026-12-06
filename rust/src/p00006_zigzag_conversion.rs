/// <https://leetcode.com/problems/zigzag-conversion/>
pub fn convert(s: String, num_rows: i32) -> String {
    if num_rows <= 1 {
        return s;
    }

    let mut rows = Vec::new();
    for _ in 0..num_rows {
        rows.push(String::new());
    }

    let mut row = 0i32;
    let mut down = true;

    for c in s.chars() {
        rows[row as usize].push(c);
        if down {
            row += 1;
            if row == num_rows - 1 {
                down = false;
            }
        } else {
            row -= 1;
            if row == 0 {
                down = true;
            }
        }
    }

    let mut out = String::new();
    for r in rows {
        out.push_str(&r);
    }
    out
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn example_1() {
        assert_eq!(
            convert("PAYPALISHIRING".to_string(), 3),
            "PAHNAPLSIIGYIR"
        );
    }

    #[test]
    fn example_2() {
        assert_eq!(
            convert("PAYPALISHIRING".to_string(), 4),
            "PINALSIGYAHRPI"
        );
    }

    #[test]
    fn example_3() {
        assert_eq!(convert("A".to_string(), 1), "A");
    }

    #[test]
    fn two_rows() {
        assert_eq!(convert("ABCD".to_string(), 2), "ACBD");
    }

    #[test]
    fn taller_than_string() {
        assert_eq!(convert("AB".to_string(), 5), "AB");
    }
}
