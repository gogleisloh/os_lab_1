#define BUFF_SIZE 256
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
int is_glass(char x)
{
	char* glass="EeYyUuIiOoAa";
	for(int i=0; i<12;i++)
	{
		if (x==glass[i]){return 1;}
	}
	return 0;
}

int main(int argc,  char**  argv)
{	
if(argc<2){perror("smth wrong with child"); exit(EXIT_FAILURE);}


char namefile[256];

char buff[BUFF_SIZE];

char write_buff[BUFF_SIZE];
int i_write =0;


	int read_pipe_n = atoi(argv[1]);
	int skoka = read(read_pipe_n,buff,BUFF_SIZE);


	int sizename=0;while(buff[sizename]!='\n'){namefile[sizename]=buff[sizename];sizename++;} 
	namefile[sizename]='\0';
	
	int file_dest = open(namefile, O_WRONLY|O_CREAT|O_TRUNC, S_IRUSR | S_IWUSR  | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH );

	
	for(int i = sizename;(i<BUFF_SIZE)&&(i<skoka);i++)
	{
		if(!is_glass(buff[i])){
			write_buff[i_write]= buff[i];i_write++;
			
		}
	}
	
	write(file_dest,write_buff,sizeof(char)*i_write);
	write(0,write_buff,sizeof(char)*i_write);
	i_write = 0;




	while(skoka>0)
{	
	skoka = read(read_pipe_n,buff,BUFF_SIZE);
	for(int i = 0;(i<BUFF_SIZE)&&(i<skoka);i++)
		{
			if(!is_glass(buff[i])){
				write_buff[i_write]= buff[i];i_write++;
				
			}
		}
	write(file_dest,write_buff,sizeof(char)*i_write);
	write(0,write_buff,sizeof(char)*i_write);
	i_write = 0;
}

close(file_dest);	
}
