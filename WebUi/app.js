const fields = ['rp','ri','rd','rff','pp','pi','pd','pff','yp','yi','yd','yff','pin_l','pin_r','pin_yaw','pin_m','pin_led','led_on','led_off'];
const chNames = ['CH1 Roll', 'CH2 Pitch', 'CH3 Thr', 'CH4 Yaw', 'CH5 Arm', 'CH6 Mode', 'CH7 Aux1', 'CH8 Aux2'];
let telemetryTimer = null;

function isWideScreen() {
    return window.innerWidth >= 960;
}

function buildUI() {
    document.querySelectorAll('input[type="number"]').forEach(inp => {
        const wrap = document.createElement('div');
        wrap.className = 'num-wrap';

        const minus = document.createElement('button');
        minus.type = 'button';
        minus.className = 'step-btn minus';
        minus.innerText = '\u2212';
        minus.addEventListener('click', (e) => {
            e.preventDefault();
            e.stopPropagation();
            stepInput(inp, -1);
        });

        const plus = document.createElement('button');
        plus.type = 'button';
        plus.className = 'step-btn plus';
        plus.innerText = '+';
        plus.addEventListener('click', (e) => {
            e.preventDefault();
            e.stopPropagation();
            stepInput(inp, 1);
        });

        inp.parentNode.insertBefore(wrap, inp);
        wrap.appendChild(minus);
        wrap.appendChild(inp);
        wrap.appendChild(plus);
    });

    const chList = document.getElementById('ch_list');
    chNames.forEach((name, idx) => {
        chList.innerHTML += `
        <div class="ch-item">
        <div class="ch-hdr"><span>${name}</span><span id="ch_val_${idx}">1500</span></div>
        <div class="ch-bar-bg">
        <div class="ch-bar-fill" id="ch_bar_${idx}"></div>
        <div class="ch-tick" style="left:25%"></div>
        <div class="ch-tick center" style="left:50%"></div>
        <div class="ch-tick" style="left:75%"></div>
        </div>
        </div>`;
    });
}

function stepInput(inp, dir) {
    const step = parseFloat(inp.step) || 1;
    const cur = parseFloat(inp.value) || 0;
    let next = cur + (dir * step);

    if (inp.id.startsWith('pin_') || inp.id.startsWith('led_')) {
        next = Math.max(0, Math.round(next));
        inp.value = next;
        return;
    }

    const decimals = step < 0.01 ? 3 : (step < 1 ? 2 : 0);
    inp.value = next.toFixed(decimals);
}

function openTab(tabId, btn) {
    document.querySelectorAll('.tab-content').forEach(el => el.classList.remove('active'));
    document.querySelectorAll('.tab-btn').forEach(el => el.classList.remove('active'));
    document.getElementById(tabId).classList.add('active');
    btn.classList.add('active');
    updateTelemetryState();
}

function updateTelemetryState() {
    const telemVisible = isWideScreen() || document.getElementById('telem').classList.contains('active');
    if (telemVisible) startTelemetry();
    else stopTelemetry();
}

function startTelemetry() {
    if (telemetryTimer) return;
    telemetryTimer = setInterval(() => {
        fetch('/telemetry').then(r => r.json()).then(d => {
            document.getElementById('val_roll').innerText  = d.roll.toFixed(1) + '\u00B0';
            document.getElementById('val_pitch').innerText = d.pitch.toFixed(1) + '\u00B0';
            document.getElementById('val_yaw').innerText   = d.yaw.toFixed(1) + '\u00B0';
            document.getElementById('val_alt').innerText   = d.alt.toFixed(1) + ' m';
            document.getElementById('val_press').innerText = d.press.toFixed(1) + ' hPa';
            document.getElementById('val_bat').innerText   = d.bat.toFixed(2) + ' V';

            const cells = Math.max(1, Math.round(d.bat / 3.85));
            document.getElementById('val_cell').innerText  = (d.bat / cells).toFixed(2) + ' V (' + cells + 'S)';

            const pitchPx = Math.max(-35, Math.min(35, d.pitch * 1.2));
            document.getElementById('horizon').setAttribute('transform', `rotate(${-d.roll}) translate(0, ${pitchPx})`);
            document.getElementById('compass').setAttribute('transform', `rotate(${-d.yaw})`);

            if (d.ch) {
                d.ch.forEach((val, idx) => {
                    document.getElementById(`ch_val_${idx}`).innerText = val;
                    const pct = Math.max(0, Math.min(100, ((val - 1000) / 1000) * 100));
                    document.getElementById(`ch_bar_${idx}`).style.width = pct + '%';
                });
            }
        }).catch(() => {});
    }, 150);
}

function stopTelemetry() {
    clearInterval(telemetryTimer);
    telemetryTimer = null;
}

window.addEventListener('resize', updateTelemetryState);

window.onload = () => {
    buildUI();
    fetch('/get').then(r => r.json()).then(data => {
        fields.forEach(f => document.getElementById(f).value = data[f]);
    });
    updateTelemetryState();
};

function showStatus(msg) {
    const st = document.getElementById('status');
    st.innerText = msg;
    st.style.display = 'block';
    setTimeout(() => st.style.display = 'none', 2800);
}

function zeroAlt() {
    fetch('/zero_alt').then(r => r.text()).then(msg => showStatus(msg));
}

function sendConfig(save) {
    const params = new URLSearchParams();
    fields.forEach(f => params.append(f, document.getElementById(f).value));
    params.append('save', save ? '1' : '0');
    fetch('/set?' + params.toString())
    .then(r => r.text())
    .then(msg => showStatus(msg));
}

function rebootESP() {
    if (!confirm("Save settings first! Reboot the flight controller now?")) return;
    stopTelemetry();
    fetch('/reboot').then(r => r.text()).then(msg => {
        showStatus(msg + " Reconnect Wi-Fi in ~5s.");
    });
}
