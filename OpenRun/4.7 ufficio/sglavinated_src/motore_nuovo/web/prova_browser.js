// Prova del gioco nel browser (V49, Claude 17/12), usata da .github/workflows/piattaforme.yml.
// Apre web/sito/404.html servita in locale, fa clic per partire, preme Invio,
// aspetta 10 s e controlla: niente errori JavaScript, wasm caricato e motore partito; salva una foto.
// Uso: node prova_browser.js http://localhost:8000/404.html
const { chromium } = require('playwright');
(async () => {
  const url = process.argv[2] || 'http://localhost:8000/404.html';
  const browser = await chromium.launch();
  const page = await browser.newPage({ viewport: { width: 1280, height: 900 } });
  const errori = [];
  page.on('pageerror', e => errori.push('pageerror: ' + e.message));
  page.on('requestfailed', r => { if (/openrun\.(js|wasm|data)$/.test(r.url())) errori.push('download fallito: ' + r.url()); });
  await page.goto(url);
  await page.click('.or-avvio');
  await page.waitForSelector('.or-avvio.or-nascosto', { state: 'attached', timeout: 30000 })
    .catch(() => errori.push('il motore non e\' partito entro 30 s'));
  await page.keyboard.press('Enter');
  await page.waitForTimeout(10000);
  const pieni = await page.evaluate(() => {
    const c = document.getElementById('canvas');
    const t = document.createElement('canvas'); t.width = c.width; t.height = c.height;
    const g = t.getContext('2d'); g.drawImage(c, 0, 0);
    const d = g.getImageData(0, 0, t.width, t.height).data;
    let n = 0; for (let i = 0; i < d.length; i += 4) if (d[i] | d[i + 1] | d[i + 2]) n++;
    return n;
  });
  await page.screenshot({ path: 'prova_browser.png' });
  await browser.close();
  console.log('pixel non neri nel canvas: ' + pieni);
  // Con WebGL il canvas puo' risultare nero alla lettura: solo avviso, fa fede la foto.
  if (pieni < 1000) console.log('avviso: canvas letto quasi nero (guarda prova_browser.png)');
  if (errori.length) { console.error(errori.join('\n')); process.exit(1); }
  console.log('BROWSER OK');
})();
