## Projeto de PDS-2: Rede Social

## Integrantes do grupo:
- Arthur Pacheco
- Gabriel Bahia
- Mateus Arantes
- Pedro Henrique
- Raphael Henrique

## Descrição inicial do problema:
O projeto consiste em desenvolver as funcionalidades de backend para um protótipo de Twitter em C++. O sistema deve ser capaz de gerenciar múltiplos usuários, suas autenticações, perfis, e as interações sociais entre eles, como a criação de posts, curtidas e comentários.

## Objetivos principais:
- Implementar as classes essenciais do sistema, como usuário, post, timeline etc utilizando os conceitos de Programação Orientada a Objetos.
- Criar um sistema para cadastro e login de usuários, garantindo a base para a interação na plataforma.
- Desenvolver as funcionalidades centrais de interação social, como a criação e exclusão de posts, o sistema para seguir outros usuários, e a possibilidade de curtir publicações.
- Estruturar a organização de dados do sistema, permitindo que as informações de usuários e posts sejam salvas.
- Implementar ferramentas de estatística e análise de dados para fornecer métricas de engajamento.

## Motivação para a escolha:
O projeto representa um desafio técnico interessante em termos de lógica de programação e gerenciamento de dados. A necessidade de controlar o estado de múltiplos objetos e garantir que suas interações ocorram de forma correta nos permite aprofundar nossos conhecimentos em C++ e, ao mesmo tempo, simular a construção de um produto de software com funcionalidades encontradas em aplicações reais do dia a dia. Além disso, o projeto permite a implementação de métodos de análise de dados, os quais são de extrema importância para o novo cenário de tecnologia.

## Funionamento do Twitter:

Compilação do Programa:
```bash
make
```

Compilação e Execução dos testes:
```bash
make test
```

Execução do programa:
```bash
make run
```

Remover aquivos auxiliares:
```bash
make clean
```

Opções de comandos para os usuários:
```bash
-criar_post
-visualizar_timeline
-alterar_perfil
-visualizar_post 
-visualizar_usuarios
-diagnostico_seguranca
-estatisticas
-seguir_usuario
-deletar_post
-meu_perfil
-fechar_programa
```

## Ferramentas:
Utilizamos as seguintes linguagem e ferramentas no desenvolvimeto do projeto:

* Linguagem: C++ 17
* Compilação: Make
* Persistência de Dados: JSON (biblioteca nlohmann/json)
* Documentação: Doxygen
* Testes unitários: Doctest
* Interface: CLI com códigos ANSI para cores e formatação.

## Apresentação:
Apresentação em slides do projeto(CANVA):
https://www.canva.com/design/DAG52yRGdwI/xiQECbzQ7frjzbTbTb-a5g/edit?utm_content=DAG52yRGdwI&utm_campaign=designshare&utm_medium=link2&utm_source=sharebutton



