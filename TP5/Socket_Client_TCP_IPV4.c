#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <netinet/in.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

// Éxécution : ./Client localhost (port supérieur à 1024)

int main(int argc, char * argv[])
{
    char buffer[200], texte[200];
    int port = atoi(argv[1]), rc, sock, i = 0, c = 'a';

    struct sockaddr_in addr;
    struct hostent * entree;

    if (argc != 3)
    {
        printf("Usage : Client_TCP Nom_Machine Numero_Port\n");
        exit(1);
    }

    addr.sin_port = htons(atoi(argv[2]));
    addr.sin_family = AF_INET;

    entree = (struct hostent *) gethostbyname(argv[1]);
    bcopy((char *) entree->h_addr, (char *) & addr.sin_addr, entree->h_length);

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (connect(sock, (struct sockaddr *) & addr, sizeof(struct sockaddr_in)) < 0)
    {
        printf("Problème de Connexion\n");
        exit(1);
    }

    while (1)
    {
        bzero(texte, sizeof(texte));
        bzero(buffer, sizeof(buffer));

        i = 0;

        printf("Entrez une ligne de texte : ");

        while((c = getchar()) != '\n') texte[i++] = c;

        send(sock, texte, strlen(texte) + 1, 0);
        recv(sock, buffer, sizeof(buffer), 0);
        printf("Reçu : %s\n\n", buffer);

        if (!strcmp("FIN",texte)) break;
    }
    
    close(sock); 

    return 1;
}