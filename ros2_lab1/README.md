# Лабораторна робота №1 — Вступ до ROS. Вузли

ROS 2 Lyrical Luth, C++17, Docker, colcon. Завдання 1.1–1.3.

## 1. Підготовка Windows

1. Відкрий PowerShell від імені адміністратора. Якщо WSL ще немає, виконай `wsl --install`, перезавантаж ПК за запитом. Далі виконай `wsl --update` та `wsl --version`.
2. Встанови Docker Desktop (https://docs.docker.com/desktop/setup/install/windows-install/). Обери WSL 2 backend і Linux containers. Запусти Docker Desktop, дочекайся запуску рушія.
3. За бажанням встанови VS Code (https://code.visualstudio.com/) та Git (https://git-scm.com/). Git потрібен для оформлення репозиторію.
4. Розпакуй архів, відкрий папку `ros2_lab1` у VS Code або PowerShell. У PowerShell виконай `Get-ChildItem -Force` і переконайся, що є Dockerfile та ros2_ws.

## 2. Завдання 1.1: середовище та збирання

У PowerShell, у каталозі `ros2_lab1`:

```powershell
 docker version
 docker run --rm hello-world
 docker build -t ros2-lab1 .
 docker run -dit --name ros2-lab1 ros2-lab1 bash
 docker exec -it ros2-lab1 /entrypoint.sh bash
```

Остання команда відкриває Bash всередині Linux-контейнера. У ньому:

```bash
 echo $ROS_DISTRO
 pwd
 colcon list
 colcon build --symlink-install
 source install/setup.bash
 ros2 pkg prefix lab1_nodes
 ros2 component types
 ros2 pkg executables lab1_nodes
```

Очікується `lyrical`, `/ros2_ws`, пакет `lab1_nodes`, завершення збірки без помилок, компонент `lab1::ComponentNode` та виконувані файли `managed_nodes`, `supervisor`.

Для створення такого пакета з нуля стандартною командою є `ros2 pkg create`, тоді як colcon знаходить і збирає пакети. Приклад у НОВОМУ порожньому робочому просторі (не виконувати в готовому пакеті):

```bash
mkdir -p /tmp/ros2_ws_init/src
cd /tmp/ros2_ws_init/src
ros2 pkg create --build-type ament_cmake --license Apache-2.0 lab1_nodes --dependencies rclcpp rclcpp_components rclcpp_lifecycle lifecycle_msgs
cd /tmp/ros2_ws_init
colcon list
```

Готовий пакет уже надано в архіві, повторно створювати його не треба. Для демонстрації можеш виконати цей приклад окремо та зробити скриншот. Повернися `cd /ros2_ws`.

## 3. Завдання 1.2: компонент

Термінал 1 (Bash у контейнері після збирання):

```bash
ros2 run rclcpp_components component_container
```

Не закривай його. Відкрий новий PowerShell (термінал 2):

```powershell
docker exec -it ros2-lab1 /entrypoint.sh bash
```

У Bash термінала 2 виконай:

```bash
ros2 component types
ros2 component load /ComponentManager lab1_nodes lab1::ComponentNode --node-name component_one
ros2 component load /ComponentManager lab1_nodes lab1::ComponentNode --node-name component_two
ros2 component list
ros2 node list
```

Очікується один менеджер `/ComponentManager` та два екземпляри одного компонента `/component_one`, `/component_two` під ним. Збережи скриншоти обох терміналів. За бажанням перевір вивантаження: `ros2 component unload /ComponentManager 1` (підстав ID першого компонента з `ros2 component list`). Заверши контейнер компонентів у терміналі 1 через Ctrl+C.

## 4. Завдання 1.3: Lifecycle Nodes і супервізор

Термінал 1 (Bash):

```bash
ros2 run lab1_nodes managed_nodes
```

Термінал 2 (Bash):

```bash
ros2 lifecycle nodes
ros2 lifecycle get /sensor_node
ros2 lifecycle get /controller_node
ros2 lifecycle list /sensor_node
```

Обидва мають бути `unconfigured [1]`. Для ручної перевірки виконай:

```bash
ros2 lifecycle set /sensor_node configure
ros2 lifecycle set /controller_node configure
ros2 lifecycle get /sensor_node
ros2 lifecycle get /controller_node
ros2 lifecycle set /sensor_node activate
ros2 lifecycle set /controller_node activate
ros2 lifecycle get /sensor_node
ros2 lifecycle get /controller_node
```

Очікувані стани: після configure — `inactive [2]`, після activate — `active [3]`. У терміналі 1 з'являються періодичні логи обох вузлів. Щоб перевірити автоматичний запуск, поверни обидва вузли в початковий стан:

```bash
ros2 lifecycle set /controller_node deactivate
ros2 lifecycle set /sensor_node deactivate
ros2 lifecycle set /controller_node cleanup
ros2 lifecycle set /sensor_node cleanup
ros2 lifecycle get /sensor_node
ros2 lifecycle get /controller_node
ros2 run lab1_nodes supervisor
ros2 lifecycle get /sensor_node
ros2 lifecycle get /controller_node
```

Супервізор використовує `GetState` та `ChangeState`, спочатку запускає sensor_node, потім controller_node. У разі помилки завершується з ненульовим кодом. Повторний запуск за стану active не виконує зайвих переходів. Очікується `Both managed nodes are active` та стан active для обох вузлів.

Додаткова перевірка завершення роботи:

```bash
ros2 lifecycle set /controller_node deactivate
ros2 lifecycle set /sensor_node deactivate
ros2 lifecycle set /controller_node cleanup
ros2 lifecycle set /sensor_node cleanup
ros2 lifecycle set /controller_node shutdown
ros2 lifecycle set /sensor_node shutdown
ros2 lifecycle get /controller_node
ros2 lifecycle get /sensor_node
```

Очікується `finalized [4]`; сам процес керованих вузлів зупини Ctrl+C у терміналі 1. `shutdown` переводить вузол у фінальний стан, але не зобов'язаний завершувати процес ОС.

## 5. Git-репозиторій

На Windows у PowerShell, у папці з Dockerfile (не всередині контейнера). За потреби спочатку налаштуй Git, підставивши свої дані:

```powershell
git config --global user.name "Your Name"
git config --global user.email "your-email@example.com"
git init -b main
git add .
git commit -m "Complete ROS 2 lab 1"
```

Створи на https://github.com/new порожній репозиторій, наприклад `ros2-lab1` (без README, .gitignore чи ліцензії). Підстав власну адресу з GitHub:

```powershell
git remote add origin https://github.com/YOUR_USERNAME/ros2-lab1.git
git push -u origin main
```

У package.xml зміни Student та student@example.com на власні дані перед комітом. За потреби зроби репозиторій приватним і надай викладачу доступ.

## 6. Докази для звіту

- Docker build і `echo $ROS_DISTRO`, `colcon list`.
- Збірка colcon та `ros2 pkg prefix lab1_nodes`.
- `ros2 component types`, `ros2 component list` і логи завантаження.
- Стани обох Lifecycle Nodes до та після ручних переходів.
- Вивід супервізора, `ros2 lifecycle get` для обох вузлів, періодичні логи.
- Додатково: deactivate, cleanup, shutdown; перевірка `finalized`.
- Git-репозиторій з вихідним кодом.

У звіті потрібно замінити очікувані результати на фактичні, вставити власні скриншоти і заповнити посилання на репозиторій. У середовищі ChatGPT Docker та ROS 2 недоступні, тому збірку й запуск тут не виконано.

## 7. Повторна робота з контейнером

`docker stop ros2-lab1` зупиняє контейнер; `docker start ros2-lab1` запускає знову зі збереженими файлами. Потім `docker exec -it ros2-lab1 /entrypoint.sh bash`.

Dockerfile копіює вихідний код у контейнер. Після редагування файлів на Windows для оновлення виконай `docker cp ros2_ws/src/. ros2-lab1:/ros2_ws/src/`, потім у новому Bash контейнера `cd /ros2_ws; colcon build --symlink-install; source install/setup.bash`. Якщо змінився Dockerfile, зупини та видали старий контейнер (`docker stop ros2-lab1`, `docker rm ros2-lab1`), заново збери образ та створи контейнер. Видалення контейнера видаляє його локальні результати збірки, але вихідні файли Windows збережуться.

## Джерела

- Методичні вказівки до ЛР №1 (надані викладачем).
- https://docs.ros.org/en/lyrical/Get-Started.html
- https://hub.docker.com/_/ros
- https://github.com/ros2/demos/tree/lyrical/composition
- https://github.com/ros2/demos/tree/lyrical/lifecycle
- https://design.ros2.org/articles/node_lifecycle.html
