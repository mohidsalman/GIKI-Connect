// App.h
// The text menus. App reads input, calls SocialNetwork, and prints the results.
#ifndef APP_H
#define APP_H

#include "SocialNetwork.h"

class App {
private:
    SocialNetwork& net;
    bool inputClosed;      // stdin ended: leave every menu and save

    // main menu
    void doRegister();
    void doLogin();

    // sessions
    void userSession(int userId);
    void adminSession(int adminId);
    void logout(int userId);

    // F2
    void sendRequest(int me);
    void handleRequests(int me);
    void showFriends(int me);
    void removeFriend(int me);
    void cancelRequest(int me);
    // F3
    void showSuggestions(int me);
    void showDegrees();
    // F4
    void newPost(int me);
    void browseMyPosts(int me);
    void undoDelete(int me);
    // F5
    void showFeed(int me);
    // F6
    void searchUser();
    void listUsers();
    // F7
    void sendMessage(int me);
    void readInbox(int me);
    void messageHistory(int me);
    // F8
    void adminDeleteUser();
    void adminDeletePost();
    void adminFriendGroups();
    void adminStats();

    // helpers
    bool ask(const std::string& prompt, std::string& out);   // false if input closed
    void printPost(const Post* p, int index = -1);
    void save();

public:
    explicit App(SocialNetwork& network) : net(network), inputClosed(false) {}
    void run();
};

#endif
