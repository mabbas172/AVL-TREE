#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    int height;

    Node* left;
    Node* right;

    Node(int value)
    {
        data = value;
        height = 1;

        left = NULL;
        right = NULL;
    }
};

class AVLTree
{
public:

    int getHeight(Node* node)
    {
        if(node == NULL)
        {
            return 0;
        }

        return node->height;
    }

    int getMax(int a, int b)
    {
        if(a > b)
        {
            return a;
        }
        else
        {
            return b;
        }
    }

    int getBalance(Node* node)
    {
        if(node == NULL)
        {
            return 0;
        }

        return getHeight(node->left) - getHeight(node->right);
    }

    Node* rightRotate(Node* y)
    {
        Node* x = y->left;
        Node* T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = 1 + getMax(getHeight(y->left),
                               getHeight(y->right));

        x->height = 1 + getMax(getHeight(x->left),
                               getHeight(x->right));

        return x;
    }

    Node* leftRotate(Node* x)
    {
        Node* y = x->right;
        Node* T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height = 1 + getMax(getHeight(x->left),
                               getHeight(x->right));

        y->height = 1 + getMax(getHeight(y->left),
                               getHeight(y->right));

        return y;
    }

    Node* insert(Node* root, int value)
    {
        if(root == NULL)
        {
            return new Node(value);
        }

        if(value < root->data)
        {
            root->left = insert(root->left, value);
        }
        else if(value > root->data)
        {
            root->right = insert(root->right, value);
        }
        else
        {
            return root;
        }

        root->height = 1 + getMax(getHeight(root->left),
                                  getHeight(root->right));

        int balance = getBalance(root);

        // LL Case
        if(balance > 1 && value < root->left->data)
        {
            return rightRotate(root);
        }

        // RR Case
        if(balance < -1 && value > root->right->data)
        {
            return leftRotate(root);
        }

        // LR Case
        if(balance > 1 && value > root->left->data)
        {
            root->left = leftRotate(root->left);

            return rightRotate(root);
        }

        // RL Case
        if(balance < -1 && value < root->right->data)
        {
            root->right = rightRotate(root->right);

            return leftRotate(root);
        }

        return root;
    }

    Node* findMin(Node* node)
    {
        Node* current = node;

        while(current->left != NULL)
        {
            current = current->left;
        }

        return current;
    }

    Node* deleteNode(Node* root, int value)
    {
        if(root == NULL)
        {
            return root;
        }

        if(value < root->data)
        {
            root->left = deleteNode(root->left, value);
        }
        else if(value > root->data)
        {
            root->right = deleteNode(root->right, value);
        }
        else
        {
            // Node with one child or no child
            if(root->left == NULL || root->right == NULL)
            {
                Node* temp;

                if(root->left != NULL)
                {
                    temp = root->left;
                }
                else
                {
                    temp = root->right;
                }

                if(temp == NULL)
                {
                    temp = root;
                    root = NULL;

                    delete temp;
                }
                else
                {
                    *root = *temp;

                    delete temp;
                }
            }
            else
            {
                // Node with two children
                Node* temp = findMin(root->right);

                root->data = temp->data;

                root->right =
                deleteNode(root->right, temp->data);
            }
        }

        if(root == NULL)
        {
            return root;
        }

        root->height = 1 + getMax(getHeight(root->left),
                                  getHeight(root->right));

        int balance = getBalance(root);

        // LL Case
        if(balance > 1 &&
           getBalance(root->left) >= 0)
        {
            return rightRotate(root);
        }

        // LR Case
        if(balance > 1 &&
           getBalance(root->left) < 0)
        {
            root->left = leftRotate(root->left);

            return rightRotate(root);
        }

        // RR Case
        if(balance < -1 &&
           getBalance(root->right) <= 0)
        {
            return leftRotate(root);
        }

        // RL Case
        if(balance < -1 &&
           getBalance(root->right) > 0)
        {
            root->right = rightRotate(root->right);

            return leftRotate(root);
        }

        return root;
    }

    void inorder(Node* root)
    {
        if(root != NULL)
        {
            inorder(root->left);

            cout << root->data << " ";

            inorder(root->right);
        }
    }

    void preorder(Node* root)
    {
        if(root != NULL)
        {
            cout << root->data << " ";

            preorder(root->left);

            preorder(root->right);
        }
    }

    void postorder(Node* root)
    {
        if(root != NULL)
        {
            postorder(root->left);

            postorder(root->right);

            cout << root->data << " ";
        }
    }
};

int main()
{
    AVLTree tree;
    Node* root = NULL;

    int choice;
    int value;

    do
    {
        cout << "\n===== AVL TREE MENU =====" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Delete Node" << endl;
        cout << "3. Inorder Traversal" << endl;
        cout << "4. Preorder Traversal" << endl;
        cout << "5. Postorder Traversal" << endl;
        cout << "6. Exit" << endl;

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
            {
                cout << "Enter Value To Insert: ";
                cin >> value;

                root = tree.insert(root, value);

                cout << "Node Inserted Successfully." << endl;

                break;
            }

            case 2:
            {
                cout << "Enter Value To Delete: ";
                cin >> value;

                root = tree.deleteNode(root, value);

                cout << "Delete Operation Completed." << endl;

                break;
            }

            case 3:
            {
                cout << "Inorder Traversal: ";

                tree.inorder(root);

                cout << endl;

                break;
            }

            case 4:
            {
                cout << "Preorder Traversal: ";

                tree.preorder(root);

                cout << endl;

                break;
            }

            case 5:
            {
                cout << "Postorder Traversal: ";

                tree.postorder(root);

                cout << endl;

                break;
            }

            case 6:
            {
                cout << "Program Ended." << endl;

                break;
            }

            default:
            {
                cout << "Invalid Choice!" << endl;
            }
        }

    }
    while(choice != 6);

    return 0;
}