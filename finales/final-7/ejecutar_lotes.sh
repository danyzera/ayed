#!/bin/bash

./bin/validador_basico -i file/xml/jugadores.xml

echo -e "\n\n"

./bin/validador_basico -i file/xml/noproblematico.xml

echo -e "\n\n"

./bin/validador_basico -i file/xml/problematico1.xml

echo -e "\n\n"

./bin/validador_basico -i file/xml/problematico2.xml

echo -e "\n\n"

./bin/validador_basico -i file/xml/problematico3.xml

echo -e "\n\n"

./bin/validador_basico -i file/xml/problematico4.xml

echo -e "\n\n"

./bin/validador_basico -i file/xml/vacio.xml