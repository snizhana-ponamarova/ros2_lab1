# Лабораторна робота №1. Вступ до ROS 2. Вузли

## Опис проєкту

Проєкт демонструє створення вузлів ROS 2 мовою C++, динамічне завантаження компонентів у спільний процес та керування життєвим циклом вузлів за допомогою супервізора.

Реалізовано:

- контейнеризоване середовище розробки на основі офіційного образу ROS 2;
- вузол-компонент `lab1::ComponentNode`, зареєстрований як спільна бібліотека;
- два керовані вузли `sensor_node` та `controller_node`;
- супервізор для послідовної конфігурації та активації керованих вузлів.

## Технології

ROS 2 Lyrical Luth, C++17, Docker, CMake, ament_cmake, colcon, rclcpp, rclcpp_components, rclcpp_lifecycle, lifecycle_msgs.

## Структура проєкту

```text
ros2_lab1/
├── Dockerfile
├── entrypoint.sh
├── README.md
└── ros2_ws/
    └── src/
        └── lab1_nodes/
            ├── CMakeLists.txt
            ├── package.xml
            └── src/
                ├── component_node.cpp
                ├── managed_nodes.cpp
                └── supervisor.cpp
```

## Збирання та запуск

Для відтворення середовища необхідний Docker із підтримкою Linux-контейнерів. Команди виконуються з кореневого каталогу репозиторію:

```bash
docker build --load -t ros2-lab1 .
docker run -dit --name ros2-lab1 ros2-lab1 bash
docker exec -it ros2-lab1 /entrypoint.sh bash
```

Скрипт `entrypoint.sh` автоматично активує системне середовище ROS 2 та, за наявності, середовище зібраного пакета.

Збирання пакета в контейнері:

```bash
colcon build --symlink-install
source install/setup.bash
ros2 pkg list | grep lab1_nodes
```

Для повторного запуску вже створеного зупиненого контейнера використовується `docker start ros2-lab1`.

## 1. Вузол-компонент

Клас `ComponentNode` успадковується від `rclcpp::Node`, приймає `rclcpp::NodeOptions` та реєструється за допомогою макросу `RCLCPP_COMPONENTS_REGISTER_NODE`. Компонент компілюється у спільну бібліотеку `liblab_component.so`.

Запуск менеджера компонентів в одному сеансі Bash контейнера:

```bash
ros2 run rclcpp_components component_container
```

Реєстрація та динамічне завантаження двох екземплярів компонента перевіряються в іншому сеансі того самого контейнера:

```bash
ros2 component types
ros2 component load /ComponentManager lab1_nodes lab1::ComponentNode --node-name component_one
ros2 component load /ComponentManager lab1_nodes lab1::ComponentNode --node-name component_two
ros2 component list
ros2 node list
```

Результат: `/component_one` та `/component_two` завантажуються в один процес під керуванням `/ComponentManager`. Перед наступним сценарієм менеджер компонентів можна зупинити через Ctrl+C.

## 2. Керовані вузли

Клас `ManagedNode` успадковується від `rclcpp_lifecycle::LifecycleNode`. Два його екземпляри виконуються в `SingleThreadedExecutor`. У стані `Active` кожен вузол виконує періодичну задачу з інтервалом 2 с.

Запуск керованих вузлів:

```bash
ros2 run lab1_nodes managed_nodes
```

Ручна конфігурація та активація в окремому сеансі Bash:

```bash
ros2 lifecycle set /sensor_node configure
ros2 lifecycle set /controller_node configure
ros2 lifecycle set /sensor_node activate
ros2 lifecycle set /controller_node activate
ros2 lifecycle get /sensor_node
ros2 lifecycle get /controller_node
```

Основні переходи життєвого циклу:

| Перехід | Початковий стан | Кінцевий стан |
| --- | --- | --- |
| `configure` | Unconfigured | Inactive |
| `activate` | Inactive | Active |
| `deactivate` | Active | Inactive |
| `cleanup` | Inactive | Unconfigured |
| `shutdown` | Active, Inactive або Unconfigured | Finalized |

## 3. Супервізор

Супервізор використовує сервіси `GetState` та `ChangeState` для визначення поточного стану вузлів і виконання необхідних переходів. Спочатку активується `sensor_node`, потім `controller_node`. У разі невдалого переходу супервізор завершується з ненульовим кодом.

Для перевірки автоматичної активації після ручного тестування вузли повертаються у стан `Unconfigured`:

```bash
ros2 lifecycle set /sensor_node deactivate
ros2 lifecycle set /controller_node deactivate
ros2 lifecycle set /sensor_node cleanup
ros2 lifecycle set /controller_node cleanup
ros2 run lab1_nodes supervisor
ros2 lifecycle get /sensor_node
ros2 lifecycle get /controller_node
```

Успішне виконання підтверджується повідомленням:

```text
[supervisor]: Both managed nodes are active
```

Завершальний перехід перевіряється командами:

```bash
ros2 lifecycle set /sensor_node shutdown
ros2 lifecycle set /controller_node shutdown
ros2 lifecycle get /sensor_node
ros2 lifecycle get /controller_node
```

Після переходу обидва вузли перебувають у стані `finalized [4]`. Для завершення процесу `managed_nodes` використовується Ctrl+C.

## Результати тестування

Тестування проведено в Docker Desktop на Windows із ROS 2 Lyrical.

| Перевірка | Результат |
| --- | --- |
| Збирання Docker-образу | Успішно |
| Збирання пакета `lab1_nodes` | 1 пакет, загальний час 9,42 с |
| Динамічне завантаження компонентів | 2 компоненти в одному процесі |
| Ручні переходи життєвого циклу | Успішно |
| Автоматична конфігурація та активація | Обидва вузли у стані `active [3]` |
| Завершення життєвого циклу | Обидва вузли у стані `finalized [4]` |

## Документація

- [ROS 2 Lyrical — офіційна документація](https://docs.ros.org/en/lyrical/)
- [Офіційні Docker-образи ROS](https://hub.docker.com/_/ros)
- [ROS 2 — життєвий цикл керованих вузлів](https://design.ros2.org/articles/node_lifecycle.html)
