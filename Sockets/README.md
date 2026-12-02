# Coordinación de sesiones y ranking por sockets

La aplicación descubre el servidor automáticamente dentro de la red local. La
primera instancia que inicia abre el listener TCP en el puerto `45454`; las
demás lo localizan por UDP en el puerto `45455` y se conectan sin configurar
una dirección IP.

Si el descubrimiento UDP está bloqueado, configura `BOMBERMAN_SERVER_HOST`
solo en los equipos cliente con la dirección IPv4 del equipo servidor. En Windows
PowerShell:

```powershell
$env:BOMBERMAN_SERVER_HOST = "192.168.1.10"
```

En el equipo servidor deja esa variable sin definir. El firewall debe permitir
tráfico TCP por `45454` y UDP por `45455`.

El cliente valida las credenciales contra sus usuarios locales y luego solicita
al servidor reservar el nombre de usuario. El servidor mantiene esa reserva
mientras viva la conexión TCP; al cerrar la aplicación o perder la conexión la
reserva se libera. El ranking se comparte como nombre, nivel, trofeos y puntaje,
y se guarda en `ranking_compartido.json` dentro del directorio de datos de la
aplicación que aloja el servidor.

Esta capa coordina sesiones y sincroniza el ranking; las cuentas y contraseñas
siguen almacenadas localmente en cada instalación.

El servidor también administra salas del modo Cooperativo. Los usuarios con
sesión iniciada pueden crear salas de 2 a 5 jugadores, consultar el contador de
ocupación, unirse y salir. El creador es el administrador: puede iniciar una
sala manualmente cuando haya al menos dos jugadores o activar el inicio
automático al llenarse. Si el administrador se desconecta, la sala se cierra.
