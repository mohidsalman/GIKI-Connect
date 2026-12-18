// App.cpp
#include "App.h"
#include "Utils.h"
#include "Sorting.h"
#include <iostream>

using std::cout;
using std::string;

static const int FEED_PAGE_SIZE = 10;     // F5 Req 3
static const int SUGGESTION_LIMIT = 5;    // F3 Req 2

// ============================== helpers ==============================

bool App::ask(const string& prompt, string& out) {
    if (inputClosed) return false;
    if (!Utils::readLine(prompt, out)) { inputClosed = true; return false; }
    out = Utils::trim(out);
    return true;
}

void App::printPost(const Post* p, int index) {
    User* author = net.getUser(p->authorId);
    cout << "  ";
    if (index >= 0) cout << index << ". ";
    cout << "[#" << p->id << "] " << (author ? author->label() : "(deleted user)")
         << "  -  " << Utils::formatTime(p->timestamp) << "\n";
    cout << "     " << p->text << "\n";
}

void App::save() {
    string err;
    if (net.save(err)) cout << "  (data saved)\n";
    else cout << "  WARNING: " << err << "\n";
}

// ============================== main menu ==============================

void App::run() {
    while (!inputClosed) {
        cout << "\n";
        Utils::line('=');
        cout << "  LINKUP  -  a terminal social network (CS214)\n";
        Utils::line('=');
        cout << "  1. Register\n"
             << "  2. Log in\n"
             << "  0. Exit\n";
        int c = Utils::readInt("Choose: ", 0, 2);
        if (c < 0) { inputClosed = true; break; }
        if (c == 0) break;
        if (c == 1) doRegister();
        if (c == 2) doLogin();
    }
    cout << "\nSaving and exiting...\n";
    save();
}

// F1 Req 1-3
void App::doRegister() {
    string username, display, password;
    cout << "\n-- Create an account --\n";
    if (!ask("Username (3-20 chars, a-z 0-9 _ .): ", username)) return;
    if (net.findByUsername(username) != nullptr) {          // early hash map check (Req 2)
        cout << "  That username is already taken.\n";
        return;
    }
    if (!ask("Display name: ", display)) return;
    if (!ask("Password (min 4 chars): ", password)) return;

    string err;
    int id = net.registerUser(username, display, password, err);
    if (id < 0) {
        cout << "  Registration failed: " << err << "\n";
        return;
    }
    cout << "  Account created. Welcome, " << net.getUser(id)->label() << "! You can log in now.\n";
    save();
}

// F1 Req 4
void App::doLogin() {
    string username, password;
    cout << "\n-- Log in --\n";
    if (!ask("Username: ", username)) return;
    if (!ask("Password: ", password)) return;

    int id = net.login(username, password);
    if (id < 0) {
        cout << "  Wrong username or password.\n";
        return;
    }
    User* u = net.getUser(id);
    if (u->isAdmin) adminSession(id);
    else userSession(id);
}

void App::logout(int userId) {
    net.endSession(userId);       // the undo stack only lasts for one session
    save();
    cout << "  Logged out.\n";
}

// ============================== user session ==============================

void App::userSession(int me) {
    User* u = net.getUser(me);
    cout << "\n  Welcome back, " << u->label() << "!\n";
    cout << "  You have " << u->unreadCount() << " unread message(s)"            // F7 Req 3
         << " and " << u->friendRequests.size() << " pending friend request(s).\n";

    while (!inputClosed) {
        cout << "\n";
        Utils::line();
        cout << "  " << u->label() << "   |  friends: " << net.friendCount(me)
             << "  |  unread: " << u->unreadCount()
             << "  |  requests: " << u->friendRequests.size() << "\n";
        Utils::line();
        cout << "  FRIENDS                       DISCOVER\n"
             << "   1. Send friend request        6. Friend suggestions\n"
             << "   2. Friend requests inbox      7. Degrees of separation\n"
             << "   3. My friends (A-Z)           8. Search for a user\n"
             << "   4. Remove a friend            9. List all users (A-Z)\n"
             << "   5. Cancel a sent request\n"
             << "  POSTS                         MESSAGES\n"
             << "  10. New post                  14. Send a message\n"
             << "  11. My posts (browse/delete)  15. Inbox (unread)\n"
             << "  12. Undo last delete          16. Message history\n"
             << "  13. News feed\n"
             << "   0. Log out\n";
        int c = Utils::readInt("Choose: ", 0, 16);
        if (c < 0) { inputClosed = true; break; }
        if (c == 0) break;
        switch (c) {
            case 1:  sendRequest(me); break;
            case 2:  handleRequests(me); break;
            case 3:  showFriends(me); break;
            case 4:  removeFriend(me); break;
            case 5:  cancelRequest(me); break;
            case 6:  showSuggestions(me); break;
            case 7:  showDegrees(); break;
            case 8:  searchUser(); break;
            case 9:  listUsers(); break;
            case 10: newPost(me); break;
            case 11: browseMyPosts(me); break;
            case 12: undoDelete(me); break;
            case 13: showFeed(me); break;
            case 14: sendMessage(me); break;
            case 15: readInbox(me); break;
            case 16: messageHistory(me); break;
        }
    }
    logout(me);
}

// ---------- F2 ----------

void App::sendRequest(int me) {
    string name, msg;
    if (!ask("Send a friend request to (username): ", name) || name.empty()) return;
    net.sendFriendRequest(me, name, msg);
    cout << "  " << msg << "\n";
}

// Req 3: always deal with the request at the FRONT of the queue.
void App::handleRequests(int me) {
    while (!inputClosed) {
        User* u = net.getUser(me);
        int senderId;
        if (!net.peekFriendRequest(me, senderId)) {
            cout << "  No pending friend requests.\n";
            return;
        }
        User* s = net.getUser(senderId);
        cout << "\n  Request 1 of " << u->friendRequests.size() << " (oldest first): from "
             << (s ? s->label() : "(deleted user)") << "\n";
        string c;
        if (!ask("  [a]ccept, [d]ecline, [b]ack: ", c)) return;
        c = Utils::toLower(c);
        if (c == "a") {
            if (net.acceptFriendRequest(me, senderId))
                cout << "  You and " << s->label() << " are now friends.\n";
        } else if (c == "d") {
            net.declineFriendRequest(me, senderId);
            cout << "  Request declined.\n";
        } else if (c == "b") {
            return;
        }
    }
}

// Req 5
void App::showFriends(int me) {
    DynamicArray<int> ids;
    net.friendsAlphabetical(me, ids);
    cout << "\n  Your friends (" << ids.size() << "), alphabetical:\n";
    if (ids.isEmpty()) cout << "  (none yet - try Friend suggestions)\n";
    for (int i = 0; i < ids.size(); i++)
        cout << "  " << (i + 1) << ". " << net.getUser(ids[i])->label() << "\n";
}

void App::removeFriend(int me) {
    showFriends(me);
    if (net.friendCount(me) == 0) return;
    string name, msg;
    if (!ask("Username to remove (blank to cancel): ", name) || name.empty()) return;
    net.removeFriend(me, name, msg);
    cout << "  " << msg << "\n";
}

void App::cancelRequest(int me) {
    DynamicArray<int> ids;
    net.sentRequests(me, ids);
    if (ids.isEmpty()) {
        cout << "  You have no pending sent requests.\n";
        return;
    }
    cout << "\n  Requests you sent that are still waiting:\n";
    for (int i = 0; i < ids.size(); i++)
        cout << "  - " << net.getUser(ids[i])->label() << "\n";
    string name, msg;
    if (!ask("Cancel the request to (username, blank to keep): ", name) || name.empty()) return;
    net.cancelFriendRequest(me, name, msg);
    cout << "  " << msg << "\n";
}

// ---------- F3 ----------

void App::showSuggestions(int me) {
    DynamicArray<int> ids, mutual;
    net.suggestFriends(me, ids, mutual, SUGGESTION_LIMIT);
    cout << "\n  People you may know (top " << SUGGESTION_LIMIT << " by mutual friends):\n";
    if (ids.isEmpty()) {
        cout << "  No suggestions yet. Suggestions come from your friends' friends.\n";
        return;
    }
    for (int i = 0; i < ids.size(); i++)
        cout << "  " << (i + 1) << ". " << net.getUser(ids[i])->label()
             << "  -  " << mutual[i] << " mutual friend" << (mutual[i] == 1 ? "" : "s") << "\n";

    string name, msg;
    if (!ask("Send a request to (username, blank to skip): ", name) || name.empty()) return;
    net.sendFriendRequest(me, name, msg);
    cout << "  " << msg << "\n";
}

// Req 3 + 4
void App::showDegrees() {
    string a, b;
    cout << "\n-- Degrees of separation --\n";
    if (!ask("First username: ", a)) return;
    if (!ask("Second username: ", b)) return;
    User* ua = net.findByUsername(a);
    User* ub = net.findByUsername(b);
    if (ua == nullptr || ua->isAdmin) { cout << "  No user called '" << a << "'.\n"; return; }
    if (ub == nullptr || ub->isAdmin) { cout << "  No user called '" << b << "'.\n"; return; }

    DynamicArray<int> path;
    if (!net.degreesOfSeparation(ua->id, ub->id, path)) {
        cout << "  " << ua->label() << " and " << ub->label()
             << " are not connected by any chain of friends.\n";
        return;
    }
    int degrees = path.size() - 1;
    cout << "  Shortest chain (" << degrees << " degree" << (degrees == 1 ? "" : "s") << "):\n  ";
    for (int i = 0; i < path.size(); i++) {
        if (i > 0) cout << " -> ";
        cout << "@" << net.getUser(path[i])->username;
    }
    cout << "\n";
}

// ---------- F4 ----------

void App::newPost(int me) {
    string text;
    if (!ask("What's on your mind? (max 280 chars)\n> ", text) || text.empty()) {
        cout << "  Nothing posted.\n";
        return;
    }
    Post* p = net.createPost(me, text);
    if (p == nullptr) cout << "  Nothing posted.\n";
    else cout << "  Posted (post #" << p->id << ") at " << Utils::formatTime(p->timestamp) << ".\n";
}

// Req 2: walk the doubly linked list both ways. next = older, prev = newer.
void App::browseMyPosts(int me) {
    User* u = net.getUser(me);
    PostNode* cur = u->posts.getHead();
    int pos = 1;
    while (!inputClosed) {
        if (cur == nullptr) {
            cout << "  You have no posts.\n";
            return;
        }
        cout << "\n  Your post " << pos << " of " << u->posts.size()
             << (cur->isNewest() ? "  (newest)" : "") << (cur->isOldest() ? "  (oldest)" : "") << "\n";
        printPost(cur->post);
        string c;
        if (!ask("  [n]ext older, [p]revious newer, [f]irst, [l]ast, [d]elete, [b]ack: ", c)) return;
        c = Utils::toLower(c);
        if (c == "n") {
            if (cur->next) { cur = cur->next; pos++; } else cout << "  That is your oldest post.\n";
        } else if (c == "p") {
            if (cur->prev) { cur = cur->prev; pos--; } else cout << "  That is your newest post.\n";
        } else if (c == "f") {
            cur = u->posts.getHead(); pos = 1;
        } else if (c == "l") {
            cur = u->posts.getTail(); pos = u->posts.size();
        } else if (c == "d") {
            int id = cur->post->id;
            // pick where to stand after the delete before the node disappears
            PostNode* after = cur->next ? cur->next : cur->prev;
            if (cur->next == nullptr) pos--;
            net.deleteOwnPost(me, id);      // Req 3: pushes onto the undo stack
            cout << "  Post #" << id << " deleted. Use 'Undo last delete' to bring it back.\n";
            cur = after;
            if (pos < 1) pos = 1;
        } else if (c == "b") {
            return;
        }
    }
}

// Req 4
void App::undoDelete(int me) {
    User* u = net.getUser(me);
    if (u->undoStack.isEmpty()) {
        cout << "  Nothing to undo this session.\n";
        return;
    }
    Post* p = net.undoDelete(me);
    cout << "  Restored (" << u->undoStack.size() << " more on the undo stack):\n";
    printPost(p);
}

// ---------- F5 ----------

void App::showFeed(int me) {
    DynamicArray<Post*> feed;
    net.buildFeed(me, feed);                    // collect + merge sort
    int n = feed.size();
    if (n == 0) {
        cout << "  Your feed is empty. Post something or add friends!\n";
        return;
    }
    int start = 0;
    while (!inputClosed) {
        int end = start + FEED_PAGE_SIZE < n ? start + FEED_PAGE_SIZE : n;
        int page = start / FEED_PAGE_SIZE + 1;
        int pages = (n + FEED_PAGE_SIZE - 1) / FEED_PAGE_SIZE;
        cout << "\n  NEWS FEED  -  posts " << (start + 1) << "-" << end << " of " << n
             << "  (page " << page << "/" << pages << ", newest first)\n";
        Utils::line();
        for (int i = start; i < end; i++) printPost(feed[i], i + 1);
        Utils::line();

        string c;
        if (!ask("  [n]ext page, [p]revious page, [j]ump to a time, [t]op, [b]ack: ", c)) return;
        c = Utils::toLower(c);
        if (c == "n") {
            if (end < n) start = end; else cout << "  You have reached the end of your feed.\n";
        } else if (c == "p") {
            if (start > 0) start = start - FEED_PAGE_SIZE < 0 ? 0 : start - FEED_PAGE_SIZE;
            else cout << "  You are already at the top.\n";
        } else if (c == "t") {
            start = 0;
        } else if (c == "j") {
            // Req 4: binary search for the first post older than the given time
            string when;
            if (!ask("  Show posts before (YYYY-MM-DD or YYYY-MM-DD HH:MM): ", when)) return;
            long long t;
            if (!Utils::parseTime(when, t)) {
                cout << "  Could not read that date.\n";
                continue;
            }
            int idx = firstPostBefore(feed.raw(), n, t);
            if (idx >= n) cout << "  No posts before " << Utils::formatTime(t) << ".\n";
            else {
                cout << "  Jumped to post " << (idx + 1) << " (binary search).\n";
                start = idx;
            }
        } else if (c == "b") {
            return;
        }
    }
}

// ---------- F6 ----------

void App::searchUser() {
    string name;
    if (!ask("Search for username: ", name) || name.empty()) return;
    int steps;
    int id = net.searchUser(name, steps);
    if (id < 0) {
        cout << "  No user called '" << name << "' (checked " << steps << " tree node(s)).\n";
        return;
    }
    User* u = net.getUser(id);
    cout << "  Found " << u->label() << " in " << steps << " step(s) of the search tree.\n"
         << "  Friends: " << net.friendCount(id) << ",  posts: " << u->posts.size() << "\n";
}

void App::listUsers() {
    DynamicArray<int> ids;
    net.listUsersAlphabetical(ids);             // recursive in-order traversal
    cout << "\n  All users (" << ids.size() << "), alphabetical:\n";
    for (int i = 0; i < ids.size(); i++) {
        User* u = net.getUser(ids[i]);
        cout << "  " << (i + 1) << ". @" << u->username << "  -  " << u->displayName << "\n";
    }
}

// ---------- F7 ----------

void App::sendMessage(int me) {
    DynamicArray<int> ids;
    net.friendsAlphabetical(me, ids);
    if (ids.isEmpty()) {
        cout << "  You can only message friends, and you have none yet.\n";
        return;
    }
    cout << "  Your friends:";
    for (int i = 0; i < ids.size(); i++) cout << " @" << net.getUser(ids[i])->username;
    cout << "\n";
    string to, text, msg;
    if (!ask("To (username): ", to) || to.empty()) return;
    if (!ask("Message: ", text)) return;
    net.sendMessage(me, to, text, msg);
    cout << "  " << msg << "\n";
}

void App::readInbox(int me) {
    User* u = net.getUser(me);
    while (!inputClosed) {
        if (u->unreadCount() == 0) {
            cout << "  No unread messages.\n";
            return;
        }
        cout << "\n  You have " << u->unreadCount() << " unread message(s).\n";
        string c;
        if (!ask("  [n]ext message, read [a]ll, [b]ack: ", c)) return;
        c = Utils::toLower(c);
        if (c == "b") return;
        if (c != "n" && c != "a") continue;
        do {
            Message* m = net.readNextMessage(me);     // oldest first
            User* s = net.getUser(m->senderId);
            cout << "  From " << (s ? s->label() : "(deleted user)") << " at "
                 << Utils::formatTime(m->timestamp) << ":\n     " << m->text << "\n";
        } while (c == "a" && u->unreadCount() > 0);
    }
}

void App::messageHistory(int me) {
    User* u = net.getUser(me);
    cout << "\n  Messages you have read (" << u->readMessages.size() << "), oldest first:\n";
    if (u->readMessages.isEmpty()) cout << "  (none)\n";
    for (int i = 0; i < u->readMessages.size(); i++) {
        Message* m = u->readMessages[i];
        User* s = net.getUser(m->senderId);
        cout << "  " << Utils::formatTime(m->timestamp) << "  " << (s ? "@" + s->username : "?")
             << ": " << m->text << "\n";
    }
}

// ============================== admin session ==============================

void App::adminSession(int adminId) {
    cout << "\n  Logged in as ADMIN.\n";
    while (!inputClosed) {
        cout << "\n";
        Utils::line();
        cout << "  ADMIN PANEL\n";
        Utils::line();
        cout << "  1. List all users\n"
             << "  2. Search for a user\n"
             << "  3. Delete a user\n"
             << "  4. Delete a post\n"
             << "  5. Friend groups (DFS)\n"
             << "  6. Degrees of separation\n"
             << "  7. Network statistics\n"
             << "  0. Log out\n";
        int c = Utils::readInt("Choose: ", 0, 7);
        if (c < 0) { inputClosed = true; break; }
        if (c == 0) break;
        switch (c) {
            case 1: listUsers(); break;
            case 2: searchUser(); break;
            case 3: adminDeleteUser(); break;
            case 4: adminDeletePost(); break;
            case 5: adminFriendGroups(); break;
            case 6: showDegrees(); break;
            case 7: adminStats(); break;
        }
    }
    logout(adminId);
}

// F8 Req 2
void App::adminDeleteUser() {
    listUsers();
    string name, confirm, msg;
    if (!ask("Username to delete (blank to cancel): ", name) || name.empty()) return;
    User* u = net.findByUsername(name);
    if (u == nullptr || u->isAdmin) { cout << "  No user called '" << name << "'.\n"; return; }
    if (!ask("  Delete " + u->label() + ", their friendships and all their posts? (y/n): ", confirm)) return;
    if (Utils::toLower(confirm) != "y") { cout << "  Cancelled.\n"; return; }
    net.deleteUser(name, msg);
    cout << "  " << msg << "\n";
    save();
}

// F8 Req 3
void App::adminDeletePost() {
    string name;
    if (!ask("Whose posts? (username): ", name) || name.empty()) return;
    User* u = net.findByUsername(name);
    if (u == nullptr || u->isAdmin) { cout << "  No user called '" << name << "'.\n"; return; }
    if (u->posts.isEmpty()) { cout << "  " << u->label() << " has no posts.\n"; return; }
    cout << "\n  Posts by " << u->label() << ":\n";
    for (PostNode* n = u->posts.getHead(); n != nullptr; n = n->next) printPost(n->post);

    string idText, msg;
    int postId;
    if (!ask("Post ID to delete (blank to cancel): ", idText) || idText.empty()) return;
    if (!Utils::toInt(idText, postId)) { cout << "  Not a number.\n"; return; }
    net.adminDeletePost(postId, msg);
    cout << "  " << msg << "\n";
    save();
}

// F8 Req 4
void App::adminFriendGroups() {
    DynamicArray<int> groupOf;
    int groups = net.friendGroups(groupOf);
    cout << "\n  The network splits into " << groups << " friend group(s):\n";
    for (int g = 0; g < groups; g++) {
        int size = 0;
        for (int id = 0; id < groupOf.size(); id++) if (groupOf[id] == g) size++;
        cout << "  Group " << (g + 1) << " (" << size << " member" << (size == 1 ? "" : "s") << "):";
        for (int id = 0; id < groupOf.size(); id++)
            if (groupOf[id] == g) cout << " @" << net.getUser(id)->username;
        cout << "\n";
    }
}

void App::adminStats() {
    int n = net.userCount();
    cout << "\n  Users (n):                 " << n << "\n"
         << "  Friendships (m):           " << net.friendshipCount() << "\n"
         << "  Posts:                     " << net.totalPosts() << "\n"
         << "  Hash map buckets:          " << net.hashBuckets()
         << "  (load factor " << (net.hashBuckets() ? (double)(n + 1) / net.hashBuckets() : 0) << ")\n"
         << "  Search tree height:        " << net.treeHeight() << "\n";
}
