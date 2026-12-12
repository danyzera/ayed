#!/bin/bash

valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./bin/validador_basico -i file/xml/jugadores.xml

echo -e "\n\n"

valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./bin/validador_basico -i file/xml/noproblematico.xml

echo -e "\n\n"

valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./bin/validador_basico -i file/xml/problematico1.xml

echo -e "\n\n"

valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./bin/validador_basico -i file/xml/problematico2.xml

echo -e "\n\n"

valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./bin/validador_basico -i file/xml/problematico3.xml

echo -e "\n\n"

valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./bin/validador_basico -i file/xml/problematico4.xml

echo -e "\n\n"

valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./bin/validador_basico -i file/xml/vacio.xml