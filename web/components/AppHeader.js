const AppHeader = {
    name: 'AppHeader',
    props: {
        layers: Object,
        refreshing: Boolean
    },
    emits: ['toggle-layer', 'refresh'],
    template: `
        <header>
            <div class="brand">
                <span class="brand-name">SKYLINE</span>
                <span class="brand-sub">live air traffic</span>
            </div>
            <div class="layer-toggles">
                <button
                    v-for="(active, key) in layers"
                    :key="key"
                    :class="['toggle-btn', key, { active }]"
                    @click="$emit('toggle-layer', key)"
                >
                    <span class="toggle-dot"></span>
                    {{ labels[key] }}
                </button>
                <button
                    :class="['toggle-btn', 'refresh-btn', { spinning: refreshing }]"
                    :disabled="refreshing"
                    @click="$emit('refresh')"
                >&#8635;</button>
            </div>
        </header>
    `,
    data() {
        return {
            labels: {
                actual:     'Actual',
                optimal:    'Optimal',
                wind_drift: 'Wind Drift'
            }
        }
    }
}

const headerStyle = document.createElement('style')
headerStyle.textContent = `
    header {
        display: flex;
        align-items: center;
        justify-content: space-between;
        padding: 0 24px;
        height: 52px;
        background: var(--surface);
        border-bottom: 1px solid var(--border);
        flex-shrink: 0;
        z-index: 100;
    }

    .brand {
        display: flex;
        align-items: baseline;
        gap: 10px;
    }

    .brand-name {
        font-family: var(--mono);
        font-size: 13px;
        font-weight: 700;
        letter-spacing: 0.2em;
        color: var(--accent);
    }

    .brand-sub {
        font-size: 11px;
        color: var(--subtext);
        letter-spacing: 0.05em;
    }

    .layer-toggles {
        display: flex;
        gap: 8px;
    }

    .toggle-btn {
        display: flex;
        align-items: center;
        gap: 7px;
        padding: 5px 12px;
        background: transparent;
        border: 1px solid var(--border);
        border-radius: 4px;
        color: var(--subtext);
        font-family: var(--sans);
        font-size: 12px;
        cursor: pointer;
        transition: all 0.15s ease;
        opacity: 0.5;
    }

    .toggle-btn.active {
        opacity: 1;
        color: var(--text);
        border-color: var(--muted);
    }

    .toggle-dot {
        width: 7px;
        height: 7px;
        border-radius: 50%;
        flex-shrink: 0;
    }

    .toggle-btn.actual     .toggle-dot { background: var(--blue); }
    .toggle-btn.optimal    .toggle-dot { background: var(--green); }
    .toggle-btn.wind_drift .toggle-dot { background: var(--red); }

    .refresh-btn {
        opacity: 1;
        font-size: 15px;
        padding: 5px 10px;
        color: var(--subtext);
        transition: color 0.15s ease, transform 0.3s ease;
    }

    .refresh-btn:hover:not(:disabled) { color: var(--accent); }
    .refresh-btn:disabled { cursor: default; opacity: 0.4; }

    .refresh-btn.spinning { animation: spin 0.7s linear infinite; }

    @keyframes spin { to { transform: rotate(360deg); } }
`
document.head.appendChild(headerStyle)
