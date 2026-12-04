/// [2. Add Two Numbers](https://leetcode.com/problems/add-two-numbers/)
pub fn add_two_numbers(
    mut l1: Option<Box<ListNode>>,
    mut l2: Option<Box<ListNode>>,
) -> Option<Box<ListNode>> {
    let mut carry = 0;
    let mut head = None;
    let mut tail = &mut head;

    while l1.is_some() || l2.is_some() || carry != 0 {
        let sum =
            carry + l1.as_ref().map_or(0, |node| node.val) + l2.as_ref().map_or(0, |node| node.val);
        carry = sum / 10;
        *tail = Some(Box::new(ListNode::new(sum % 10)));
        tail = &mut tail.as_mut().unwrap().next;
        l1 = l1.and_then(|node| node.next);
        l2 = l2.and_then(|node| node.next);
    }

    head
}

#[derive(PartialEq, Eq, Clone, Debug)]
pub struct ListNode {
    pub val: i32,
    pub next: Option<Box<ListNode>>,
}

impl ListNode {
    #[inline]
    fn new(val: i32) -> Self {
        ListNode { next: None, val }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    fn list(values: &[i32]) -> Option<Box<ListNode>> {
        let mut head = None;
        for &val in values.iter().rev() {
            head = Some(Box::new(ListNode { val, next: head }));
        }
        head
    }

    #[test]
    fn example_1() {
        assert_eq!(
            add_two_numbers(list(&[2, 4, 3]), list(&[5, 6, 4])),
            list(&[7, 0, 8])
        );
    }

    #[test]
    fn example_2() {
        assert_eq!(add_two_numbers(list(&[0]), list(&[0])), list(&[0]));
    }

    #[test]
    fn example_3() {
        assert_eq!(
            add_two_numbers(list(&[9, 9, 9, 9, 9, 9, 9]), list(&[9, 9, 9, 9])),
            list(&[8, 9, 9, 9, 0, 0, 0, 1])
        );
    }
}
