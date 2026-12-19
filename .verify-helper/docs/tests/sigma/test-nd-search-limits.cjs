'use strict';
const assert=require('node:assert/strict');
const N=require('./sigma-samples-nd.js');
const input='x,y,z,value\n0,0,0,2\n0,0,1,2\n0,1,0,2\n1,0,0,2';
const {degreeMin,degreeMax,unknownMin,unknownMax,...defaults}=N.searchLimits();
assert.deepEqual([degreeMin,degreeMax,unknownMin,unknownMax],[0,6,1,96]);
assert.deepEqual(defaults,{maxDegree:4,maxUnknowns:96});
for(const [maxDegree,maxUnknowns,expectedDegree,expectedUnknowns] of [
 [undefined,undefined,4,96],[23,180,6,96],[5,78,5,78],[-1,0,0,1],
 ['3.9',9.8,3,9],[NaN,Infinity,4,96],[null,null,4,96]
]){
 const options={maxDegree,maxUnknowns,sampleDimensions:3},l=N.searchLimits(options),r=N.analyze(input,options);
 assert.deepEqual([l.maxDegree,l.maxUnknowns],[expectedDegree,expectedUnknowns]);
 assert.deepEqual([r.search.maxDegree,r.search.maxUnknowns],[l.maxDegree,l.maxUnknowns]);
 assert.deepEqual([options.maxDegree,options.maxUnknowns],[maxDegree,maxUnknowns]);
}
console.log('PASS ND displayed settings share exact preexisting solver clamps and defaults without changing requested values');
