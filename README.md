# USR_SYS - User Follower Management System

A simple C program that implements a social network-like user management system. It uses custom linked lists to independently manage "followers" and "following" relationships between users.

## Features

- Create user records (ID, name)
- Form connections between users (Follow functionality)
- Update user information
- Delete a user safely (automatically removes their references from other users' follower/following lists)
- Print individual user summary (ID, name, and connection counts)
- Print detailed lists of a user's followers and who they are following

## Data Structure

The project uses two structures; one for the main user data and another as a linked list node to manage the relationship pointers:

```c
typedef struct user user;

typedef struct user_list {
    user *u;
    struct user_list *next;
} user_list;

struct user {
    unsigned int id;
    char *name;
    
    unsigned int following_count;
    unsigned int followers_count;
    
    user_list *following;
    user_list *followers;
};
```

## Functions

| Function | Description |
|----------|-------------|
| `creat_user()` | Creates a new user instance |
| `follow_user()` | Makes one user follow another user |
| `print_user()` | Prints a user's basic info and connection counts |
| `print_following()` | Prints the list of users a specific user is following |
| `print_followers()` | Prints the list of users following a specific user |
| `update_user()` | Updates a user's ID and name |
| `delete_user()` | Deletes a user and cleanly removes them from all connection lists |
| `remove_from_list()` | *(Helper)* Removes a specific user node from a connection list |
| `free_user_list()` | *(Helper)* Frees an entire connection linked list in memory |

## Compilation and Usage

```bash
gcc user_manager.c -o user_manager
./user_manager
```

## Requirements

- GCC or any C compiler
- Standard C library (stdio.h, stdlib.h, string.h)
