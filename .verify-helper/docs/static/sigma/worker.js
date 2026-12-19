const BUILD='20261220-sigma1';
importScripts('engine.js?v='+BUILD,'optimize.js?v='+BUILD,'modular.js?v='+BUILD,'rewrite.js?v='+BUILD,'sigma-geometric.js?v='+BUILD,'sigma-nested.js?v='+BUILD,'sigma-binomial-range.js?v='+BUILD,'sigma-periodic.js?v='+BUILD,'sigma-piecewise.js?v='+BUILD,'sigma-vandermonde.js?v='+BUILD,'queries.js?v='+BUILD,'sigma-samples-nd.js?v='+BUILD,'samples.js?v='+BUILD);
self.onmessage=event=>{try{self.postMessage({build:BUILD,result:SigmaQueries.run(event.data.source,event.data.options)})}catch(e){self.postMessage({build:BUILD,error:e.message})}};
