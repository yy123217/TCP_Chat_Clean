#include <stdio.h>
#include <stdlib.h>
#include<winsock2.h>
#pragma comment(lib,"ws2_32.a")//widows网络库
/* run this program using the console pauser or add your own getch, system("pause") or input loop */

int main(int argc, char *argv[]) {
	
	WSADATA wsaData;
	WSAStartup(MAKEWORD(2,2),&wsaData);
	//创建套接字
	SOCKET server_socket=socket(AF_INET,SOCK_STREAM,0);
	//绑定端口
	struct sockaddr_in server_addr;
	server_addr.sin_family=AF_INET;
	server_addr.sin_addr.s_addr=INADDR_ANY;
	server_addr.sin_port=htons(8888);//端口号 
	bind(server_socket,(struct sockaddr*)&server_addr,sizeof(server_addr));
	//监听端口 
	listen(server_socket,5);
	printf("服务端已连接，正在等待客户端链接(端口8888)...\n");
	//接受链接
	SOCKET client_socket=accept(server_socket,NULL,NULL);
	printf("客户端已连接，开始接收消息\n");
	//接收消息
	char buffer[1024];
	while(1){
		int bytes_received=recv(client_socket,buffer,sizeof(buffer),0);
		if(bytes_received>0){
			buffer[bytes_received]='\0';
			printf("收到消息:%s\n",buffer); 
		}
	} 
	closesocket(client_socket);
	closesocket(server_socket);
	WSACleanup(); 

	return 0;
}
