/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        int length = 0;  //length of LL
        ListNode* temp = head;
        while(temp != NULL){
            length++;
            temp = temp->next;
        }

        if(n == length){  //head of LL
            return head->next;
        }

        temp = head;   //find node before nth node
        for(int i = 1; i < length - n; i++){
            temp = temp->next;
        }

        temp->next = temp->next->next;

        return head;
    }
};