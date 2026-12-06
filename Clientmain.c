#include<stdio.h>
#include<stdlib.h>
#include<winsock2.h>
#include<string.h>
#pragma comment(lib,"ws2_32.a")
int main(int argc,char *argv[])
{
	WSADATA wsaData;
	WSAStartup(MAKEWORD(2,2),&wsaData);
	//创建套接字
	SOCKET client_socket=socket(AF_INET,SOCK_STREAM,0);
	//准备服务端的地址
	struct sockaddr_in server_addr;
	server_addr.sin_family=AF_INET;
	server_addr.sin_addr.s_addr=inet_addr("127.0.0.1");
	server_addr.sin_port=htons(8888);
	if(connect(client_socket,(struct sockaddr*)&server_addr,sizeof(server_addr))==SOCKET_ERROR){
		printf("链接服务端失败，请确保服务端已经运行\n");
		return 1;
	}
	printf("连接服务端成功,请输入你要发送的消息(输入 quit 退出):");
	//发送消息
	char buffer[1024];
	while(1)
	{
		fgets(buffer,sizeof(buffer),stdin);//读取输入
		if(strncmp(buffer,"quit",4)==0) break;
		send(client_socket,buffer,strlen(buffer),0);//发送 
	 } 
	 closesocket(client_socket);
	 WSACleanup();
	return 0;
}
//网络库链接 -lws2_32 
