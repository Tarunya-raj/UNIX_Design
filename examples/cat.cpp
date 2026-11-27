/* Recreating cat command working to understand unix systems calls
open(), read(), write to terminal etc.*/

#include <iostream>
#include <fcntl.h>
#include <unistd.h>

void writeToTerminal(int fd)
{
	char buffer[1024];
	int bytesRead=0;
	while(bytesRead=read(fd, buffer, sizeof(buffer)/sizeof(char)))
	{
		size_t bytesWrote= write(STDOUT_FILENO,buffer, bytesRead);
		if(bytesWrote <0)
		{
			char msg[]="Error writing File";
			write(STDERR_FILENO, msg, sizeof(msg));
		}

	}
	if(bytesRead == -1)
	{
		std::cout<<"Error reading file\n";
	}
	std::cout<<"------------EOF_REACHED------------\n";

}	


int main(int argc, char* argv[])
{
	if(argc != 2)
	{
		std::cerr<<"Error Ussage ./mycat pathname\n";
		return -1;
	}
	int fd= open(argv[1], O_RDONLY);
	if(-1 == fd)
	{
		std::cerr<<"Unable to oepn file\n";
		return -1;
	}
	writeToTerminal(fd);
	close(fd);
	return 0;
}
