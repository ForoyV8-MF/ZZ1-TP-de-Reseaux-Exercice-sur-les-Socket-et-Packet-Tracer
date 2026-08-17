#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <netinet/in.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

// Éxécution : (port supérieur à 1024)

char * inverser_mot(char donnée[])
{
    char * inversion;

    strcpy(inversion, donnée);

    for(int i = strlen(donnée) - 1, j = 0; i >= 0; i--, j++)
        inversion[j] = donnée[i];

    inversion[strlen(inversion)] = '\n';
    inversion[strlen(inversion) + 1] = '\0';

    return inversion;
}

int longueur_mot(char donnée[])
{
    int i = 0;

    while(donnée[i] != '\0')
        i++;

    return i;
}

char * inverser_casse(char donnée[])
{
    int i = 0;

    while(donnée[i] != '\0')
    {
        if(donnée[i] >= 'A' && donnée[i] <= 'Z') 
            donnée[i] += 32;
        else if(donnée[i] >= 'a' && donnée[i] <= 'z')
            donnée[i] -= 32;
        i++;
    }

    donnée[strlen(donnée)] = '\n';
    donnée[strlen(donnée) + 1] = '\0';

    return donnée;
}

int main(int argc, char * argv[])
{
    int s_ecoute, s_com, lg_app, i = 0, j = 0;

    struct sockaddr_in adr;
    struct sockaddr_storage recep;

    char buf[1500], renvoi[1500], host[1024], service[20];

    s_ecoute = socket(AF_INET, SOCK_STREAM, 0);
    printf("Création de la Socket\n");

    adr.sin_family = AF_INET;
    adr.sin_port = htons(atoi(argv[1]));
    adr.sin_addr.s_addr = INADDR_ANY;

    if (bind(s_ecoute, (struct sockaddr *) & adr, sizeof(struct sockaddr_in)) != 0)
    {
        printf("Problème de bind sur v4\n");
        exit(1);
    }

    if (listen(s_ecoute,5) != 0)
    {
        printf("Problème d'écoute\n");
        exit(1);
    }

    printf("En attente de connexion\n");

    while(1)
    {
        s_com = accept(s_ecoute, (struct sockaddr *) & recep, (socklen_t *) & lg_app);
        getnameinfo((struct sockaddr *) & recep, sizeof (recep), host, sizeof(host), service, sizeof(service), 0); // Optionnelle pour info
        printf("Reçu de %s venant du port %s\n\n", host, service); // Optionnnelle
        lg_app = sizeof(recep);

        while (1)
        {
            recv(s_com, buf, sizeof(buf), 0);
            printf("Buffer reçu %s\n", buf);

            // Switch case ?

            if(!strcmp(buf, "INVERSER_MOT"))
            {
                const void * Message = "Quel mot faut-il inverser ?";
                send(s_com, Message, strlen(Message), 0);

                bzero(buf, sizeof(buf));
                recv(s_com, buf, sizeof(buf), 0);

                strcpy(renvoi, inverser_mot(buf));
            }

            else if(!strcmp(buf, "LONGUEUR_MOT"))
            {
                const void * Message = "Quel mot faut-il connaître la longueur ?";
                send(s_com, Message, strlen(Message), 0);

                bzero(buf, sizeof(buf));
                recv(s_com, buf, sizeof(buf), 0);

                char lg[4];
                sprintf(lg, "%d", longueur_mot(buf));

                strcpy(renvoi, lg);
                renvoi[strlen(lg)] = '\n';
                renvoi[strlen(lg) + 1] = '\0';
            }

            else if(!strcmp(buf, "INVERSER_CASSE"))
            {
                const void * Message = "Quel mot faut-il inverser la casse ?";
                send(s_com, Message, strlen(Message), 0);

                bzero(buf, sizeof(buf));
                recv(s_com, buf, sizeof(buf), 0);
                
                strcpy(renvoi, inverser_casse(buf));
            }

            else if(!strcmp(buf, "FIN"))
            {
                const char * Message = "Fin de la communication";
                send(s_com, Message, strlen(Message), 0);
                printf("Réponse envoyée %s\n", Message);
                break;
            }

            else
                strcpy(renvoi, "Aucun service reconnu\n");

            send(s_com, renvoi, strlen(renvoi), 0);
            printf("Réponse envoyée %s\n", renvoi);

            bzero(buf, sizeof(buf));
        }

        close(s_com);
        break;
    }

    close(s_ecoute);

    return 1;
}
