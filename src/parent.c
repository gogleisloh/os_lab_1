#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#define BUFF_SIZE_NAME_FILES 512
int main()
{
	write(0,"File1?\nAnd File2?\n", sizeof("File1?\nAnd File2?\n"));
	char buff[BUFF_SIZE_NAME_FILES];
	read(0,buff, sizeof(char)*BUFF_SIZE_NAME_FILES);
	int sizenamefile1 = 0;
	int sizenamefile2 = 0;
	int i=0;

	while((i<BUFF_SIZE_NAME_FILES)&&(strchr(" \n\t",buff[i]))){i++;}
		if(i>=BUFF_SIZE_NAME_FILES){write(0,"Please, stop",sizeof("Please, stop")); perror("too many    in name of file1 input.");exit(EXIT_FAILURE); }
	while((i<BUFF_SIZE_NAME_FILES)&&(!strchr(" \n\t",buff[i]))){i++; sizenamefile1++;}
		if(i>=BUFF_SIZE_NAME_FILES){write(0,"Please, stop",sizeof("Please, stop"));perror("too many signs in name of file1 input.");exit(EXIT_FAILURE);}
	char namefile1[sizenamefile1+1];
	strncpy(namefile1,buff+i-sizenamefile1,sizenamefile1);
	namefile1[sizenamefile1]='\0';

	read(0,buff, sizeof(char)*BUFF_SIZE_NAME_FILES);
	i=0;

	while((i<BUFF_SIZE_NAME_FILES)&&(strchr(" \n\t",buff[i]))){i++;}
		if(i>=BUFF_SIZE_NAME_FILES){write(0,"Please, stop",sizeof("Please, stop")); perror("too many    in name of file2 input.");exit(EXIT_FAILURE); }
	while((i<BUFF_SIZE_NAME_FILES)&&(!strchr(" \n\t",buff[i]))){i++; sizenamefile2++;}
		if(i>=BUFF_SIZE_NAME_FILES){write(0,"Please, stop",sizeof("Please, stop"));perror("too many signs in name of file2 input.");exit(EXIT_FAILURE);}
	char namefile2[sizenamefile2+1];
	strncpy(namefile2,buff+i-sizenamefile2,sizenamefile2);
	namefile2[sizenamefile2]='\0';

	int  pipe1[2], pipe2[2];
	if(pipe(pipe1)<0){perror("nopip1");exit(EXIT_FAILURE);}
	if(pipe(pipe2)<0){perror("nopip2");exit(EXIT_FAILURE);}



	write(pipe1[1],namefile1,sizeof(namefile1));
	write(pipe2[1],namefile2,sizeof(namefile2));



int n_stroki=0;
while(strncmp(buff, "exit", 4)!=0)
{
	read(0,buff, sizeof(char)*BUFF_SIZE_NAME_FILES);
	if(strchr(buff,'\n'))
	{
		n_stroki++;
	}
int kolvo_buf=0;
for(int i=0;i<BUFF_SIZE_NAME_FILES;i++)
{	kolvo_buf++;
	if(buff[i]=='\n')
	{
		break;
	}
}

char bufbuf[kolvo_buf];
strncpy(bufbuf,buff,kolvo_buf);
if(strncmp(buff, "exit", 4)!=0){
if(n_stroki%2==0){write(pipe2[1],"\n",sizeof("\n")); write(pipe2[1],bufbuf, sizeof(char)*kolvo_buf);}
if(n_stroki%2!=0){write(pipe1[1],"\n",sizeof("\n")); write(pipe1[1],bufbuf, sizeof(char)*kolvo_buf);}
}}
write(0,"\n",sizeof("\n"));
write(0,"\n",sizeof("\n"));
write(0,"\n",sizeof("\n"));




pid_t pid1=fork();

if(pid1==0)
{
	close(pipe1[1]);
	char pipe_to_str[10];
	sprintf(pipe_to_str,"%d",pipe1[0]);
	execlp("./child","child",pipe_to_str, NULL);
	
}
else 
{
pid_t pid2=fork();
if(pid2==0){
	close(pipe2[1]);
	char pipe_to_str[10];
	sprintf(pipe_to_str,"%d",pipe2[0]);
	execlp("./child","child",pipe_to_str, NULL);write(0,"doch",sizeof("doch"));}
		

}
}
