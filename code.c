#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct user user;

/** Structure to represent a node in the following/followers linked lists */
typedef struct user_list
{
    user *u;
    struct user_list *next;
} user_list;

/** Structure to represent a user */
struct user
{
    unsigned int id;
    char *name;
    
    unsigned int following_count;
    unsigned int followers_count;
    
    user_list *following;
    user_list *followers;
};

/** Function to create a new user */
user * creat_user(unsigned int id, char *name)
{
    user *new = malloc(sizeof(user));
    if (!new) return (NULL);

    new->id = id;
    new->name = malloc(strlen(name) + 1);
    if (!new->name)
    {
        printf("name error\n");
        free(new);
        return (NULL);
    }

    strcpy(new->name, name);
    
    new->following_count = 0;
    new->followers_count = 0;
    new->following = NULL;
    new->followers = NULL;

    return (new);
}

/** Helper function to remove a user from a linked list */
void remove_from_list(user_list **head, user *target)
{
    user_list *temp = *head;
    user_list *prev = NULL;

    while (temp && temp->u != target)
    {
        prev = temp;
        temp = temp->next;
    }

    if (!temp) return;

    if (!prev)
        *head = temp->next;
    else
        prev->next = temp->next;

    free(temp);
}

/** Helper function to free an entire user list */
void free_user_list(user_list *head)
{
    user_list *temp;
    while (head)
    {
        temp = head;
        head = head->next;
        free(temp);
    }
}

/** Function to make a user follow another user */
void follow_user(user *follower, user *followed)
{
    if (!follower || !followed || follower == followed)
        return;

    user_list *temp = follower->following;
    while (temp)
    {
        if (temp->u == followed)
        {
            printf("%s is already following %s\n", follower->name, followed->name);
            return;
        }
        temp = temp->next;
    }

    user_list *new_following = malloc(sizeof(user_list));
    new_following->u = followed;
    new_following->next = follower->following;
    follower->following = new_following;
    follower->following_count++;

    user_list *new_follower = malloc(sizeof(user_list));
    new_follower->u = follower;
    new_follower->next = followed->followers;
    followed->followers = new_follower;
    followed->followers_count++;
}

/** Function to print user information */
void print_user(user *u)
{
    if (u)
        printf("User id: %u, name: %s, Followers: %u, Following: %u\n", 
               u->id, u->name, u->followers_count, u->following_count);
    else
        printf("User not Found!\n");
}

/** Function to print who this user is following */
void print_following(user *u)
{
    if (!u) return;
    
    printf("\n[%s] is following (%u users):\n", u->name, u->following_count);
    user_list *temp = u->following;
    while (temp)
    {
        printf(" - ID: %u | Name: %s\n", temp->u->id, temp->u->name);
        temp = temp->next;
    }
}

/** Function to print followers of this user */
void print_followers(user *u)
{
    if (!u) return;
    
    printf("\nFollowers of [%s] (%u users):\n", u->name, u->followers_count);
    user_list *temp = u->followers;
    while (temp)
    {
        printf(" - ID: %u | Name: %s\n", temp->u->id, temp->u->name);
        temp = temp->next;
    }
}

/** Function to update user information */
void update_user(user *u, unsigned int new_id, char *name)
{
    if (!u) return;
    
    u->name = realloc(u->name, strlen(name) + 1);
    strcpy(u->name, name);
    u->id = new_id;
}

/** Function to delete a user */
void delete_user(user *u)
{
    if (!u) return;

    user_list *temp = u->following;
    while (temp)
    {
        remove_from_list(&(temp->u->followers), u);
        temp->u->followers_count--;
        temp = temp->next;
    }

    temp = u->followers;
    while (temp)
    {
        remove_from_list(&(temp->u->following), u);
        temp->u->following_count--;
        temp = temp->next;
    }

    free_user_list(u->following);
    free_user_list(u->followers);

    free(u->name);
    free(u);
}

int main(void)
{
    user *u1 = creat_user(1, "Ali");
    user *u2 = creat_user(2, "Mohammed");
    user *u3 = creat_user(3, "Saud");

    follow_user(u1, u2); 
    follow_user(u1, u3); 
    follow_user(u2, u1); 

    print_user(u1);
    print_user(u2);
    
    print_following(u1);
    print_followers(u1);

    printf("\n--- Updating Ali to Ali_Updated (ID: 99) ---\n");
    update_user(u1, 99, "Ali_Updated");
    print_user(u1);
    print_followers(u2); 

    printf("\n--- Deleting Saud (ID: 3) ---\n");
    delete_user(u3);
    
    print_following(u1);

    delete_user(u1);
    delete_user(u2);

    return (0);
}
