/*
WebSocket client for ESP8266 Gaming Console.
Compatible with Cloudflared tunnels and local LAN access.
All command and variable names preserved.
*/

(function () {
    // --- config ---
    const WS_PATH = '/ws'; // matches ESP AsyncWebServer path
    const RECONNECT_MS = 1000; // faster reconnect for Cloudflared
    const PAYLOAD_STYLE = 'plain'; // 'plain' or 'json'

    // --- command map ---
    const CMD = {
        UP_HIGH: 'UP_HIGH', UP_LOW: 'UP_LOW',
        DOWN_HIGH: 'DOWN_HIGH', DOWN_LOW: 'DOWN_LOW',
        LEFT_HIGH: 'LEFT_HIGH', LEFT_LOW: 'LEFT_LOW',
        RIGHT_HIGH: 'RIGHT_HIGH', RIGHT_LOW: 'RIGHT_LOW',
        PAUSE: 'PAUSE_PLAY', RESTART: 'RESTART', MUTE: 'MUTE'
    };

    // DOM refs
    const wsIndicator = document.getElementById('ws-indicator');
    const lastText = document.getElementById('last-text');

    // Build ws url: supports Cloudflared (https → wss) and local fallback
    function buildWsUrl() {
        const proto = (location.protocol === 'https:' ? 'wss:' : 'ws:');
        const host = location.host || '192.168.126.176'; // fallback to ESP IP if opened as file://
        return proto + '//' + host + WS_PATH;
    }

    let ws = null;
    let reconnectTimer = null;

    function setStatus(connected) {
        wsIndicator.textContent = connected ? 'Connected' : 'Disconnected';
        wsIndicator.style.color = connected ? 'lightgreen' : '#f43f5e';
    }

    function connect() {
        const url = buildWsUrl();
        try {
            ws = new WebSocket(url);
        } catch (e) {
            console.warn('WebSocket constructor failed', e);
            scheduleReconnect();
            return;
        }

        ws.addEventListener('open', () => {
            console.log('WS open', url);
            setStatus(true);
            if (reconnectTimer) { clearTimeout(reconnectTimer); reconnectTimer = null; }
            // Optional: request initial state from ESP if supported
            ws.send('states');
        });

        ws.addEventListener('message', (ev) => {
            console.log('WS msg', ev.data);
            lastText.textContent = ev.data;
        });

        ws.addEventListener('close', () => {
            console.log('WS closed');
            setStatus(false);
            scheduleReconnect();
        });

        ws.addEventListener('error', (e) => {
            console.log('WS error', e);
            if (ws) ws.close();
        });
    }

    function scheduleReconnect() {
        if (reconnectTimer) return;
        reconnectTimer = setTimeout(() => { connect(); reconnectTimer = null; }, RECONNECT_MS);
    }

    function sendRaw(s) {
        if (!ws || ws.readyState !== WebSocket.OPEN) {
            console.warn('WS not open — cannot send:', s);
            return;
        }
        ws.send(s);
        lastText.textContent = s;
    }

    function sendCommand(cmd) {
        if (PAYLOAD_STYLE === 'plain') {
            sendRaw(cmd);
        } else {
            sendRaw(JSON.stringify({ cmd: cmd }));
        }
    }

    // Attach press/release handlers for directional buttons
    function attachPressRelease(id, highCmd, lowCmd) {
        const el = document.getElementById(id);
        if (!el) return;

        // mouse
        el.addEventListener('mousedown', (e) => { e.preventDefault(); sendCommand(highCmd); });
        el.addEventListener('mouseup', (e) => { e.preventDefault(); sendCommand(lowCmd); });
        el.addEventListener('mouseleave', (e) => { e.preventDefault(); sendCommand(lowCmd); });

        // touch
        el.addEventListener('touchstart', (e) => { e.preventDefault(); sendCommand(highCmd); }, { passive: false });
        el.addEventListener('touchend', (e) => { e.preventDefault(); sendCommand(lowCmd); });
        el.addEventListener('touchcancel', (e) => { e.preventDefault(); sendCommand(lowCmd); });

        // keyboard accessibility
        el.addEventListener('keydown', (e) => { if (e.key === ' ' || e.key === 'Enter') { e.preventDefault(); sendCommand(highCmd); } });
        el.addEventListener('keyup', (e) => { if (e.key === ' ' || e.key === 'Enter') { e.preventDefault(); sendCommand(lowCmd); } });
    }

    // Attach single-click toggles
    function attachToggle(id, cmd, isToggle = false) {
        const el = document.getElementById(id);
        if (!el) return;
        el.addEventListener('click', (e) => {
            e.preventDefault();
            sendCommand(cmd);
            if (isToggle) {
                const pressed = el.getAttribute('aria-pressed') === 'true';
                el.setAttribute('aria-pressed', String(!pressed));
            }
        });
    }

    // Map buttons
    attachPressRelease('btn-up', CMD.UP_HIGH, CMD.UP_LOW);
    attachPressRelease('btn-down', CMD.DOWN_HIGH, CMD.DOWN_LOW);
    attachPressRelease('btn-left', CMD.LEFT_HIGH, CMD.LEFT_LOW);
    attachPressRelease('btn-right', CMD.RIGHT_HIGH, CMD.RIGHT_LOW);

    attachToggle('btn-pause', CMD.PAUSE, true);
    attachToggle('btn-restart', CMD.RESTART, false);
    attachToggle('btn-mute', CMD.MUTE, true);

    // Keyboard global shortcuts (WASD + arrows)
    function impulse(cmdHigh, cmdLow) {
        sendCommand(cmdHigh);
        setTimeout(() => sendCommand(cmdLow), 120);
    }

    window.addEventListener('keydown', (e) => {
        const k = e.key;
        switch (k) {
            case 'ArrowUp': case 'w': case 'W': impulse(CMD.UP_HIGH, CMD.UP_LOW); break;
            case 'ArrowDown': case 's': case 'S': impulse(CMD.DOWN_HIGH, CMD.DOWN_LOW); break;
            case 'ArrowLeft': case 'a': case 'A': impulse(CMD.LEFT_HIGH, CMD.LEFT_LOW); break;
            case 'ArrowRight': case 'd': case 'D': impulse(CMD.RIGHT_HIGH, CMD.RIGHT_LOW); break;
            case ' ': sendCommand(CMD.PAUSE); break;
            case 'm': case 'M': sendCommand(CMD.MUTE); break;
            case 'r': case 'R': sendCommand(CMD.RESTART); break;
        }
    });

    // Start connection
    connect();

    // Expose for debugging
    window._espConsole = { connect, sendCommand };
})();
